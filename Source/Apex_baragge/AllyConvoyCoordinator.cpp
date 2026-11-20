#include "AllyConvoyCoordinator.h"

#include "AllyConvoyRules.h"
#include "AllyVehicleBridge.h"
#include "AllyVehicleDestructionComponent.h"
#include "AIController.h"
#include "BrainComponent.h"
#include "Components/ArrowComponent.h"
#include "Components/BoxComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SceneComponent.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "NavigationData.h"
#include "NavigationPath.h"
#include "NavigationSystem.h"

namespace
{
    // Check that a convoy vehicle exists and has not been destroyed.
    bool Alive(const APawn* Vehicle)
    {
        if (!IsValid(Vehicle) || Vehicle->IsActorBeingDestroyed()) return false;

        const UAllyVehicleDestructionComponent* Destruction = Vehicle->FindComponentByClass<UAllyVehicleDestructionComponent>();
        return !Vehicle->ActorHasTag(TEXT("DestroyedVehicle")) && (!Destruction || !Destruction->bDestroyed);
    }


    // Read collision half extents used for vehicle clearance checks.
    FVector HalfSize(const APawn* Vehicle)
    {
        if (const UBoxComponent* Body = Cast<UBoxComponent>(Vehicle->GetRootComponent())) return Body->GetScaledBoxExtent();

        if (const UPrimitiveComponent* Body = Cast<UPrimitiveComponent>(Vehicle->GetRootComponent()))
        {
            return Body->CalcBounds(FTransform(FQuat::Identity, FVector::ZeroVector, Body->GetComponentScale())).BoxExtent;
        }
        return FVector(200.0, 130.0, 80.0);
    }


    // Read the vehicle driving direction from its arrow or actor transform.
    FVector Forward(const APawn* Vehicle)
    {
        TInlineComponentArray<UArrowComponent*> Arrows(Vehicle);
        for (const UArrowComponent* Arrow : Arrows)
        {
            if (Arrow->GetFName() == TEXT("ForwardArrow")) return Arrow->GetForwardVector().GetSafeNormal2D();
        }
        return Vehicle->GetActorForwardVector().GetSafeNormal2D();
    }


    // Sweep the vehicle collision box toward a candidate position.
    bool SweepVehicle(APawn* Vehicle, const FVector& End, FHitResult& Hit, double ExtraYaw = 0.0)
    {
        FVector Extent = HalfSize(Vehicle);
        Extent.X += 15.0;
        Extent.Y += 15.0;
        Extent.Z *= 0.65;
        const FRotator Rotation = Vehicle->GetActorRotation() + FRotator(0.0, ExtraYaw, 0.0);
        FCollisionQueryParams Query(SCENE_QUERY_STAT(AllyConvoy), false, Vehicle);
        return Vehicle->GetWorld()->SweepSingleByChannel(Hit, Vehicle->GetActorLocation(), End,
            Rotation.Quaternion(), ECC_Visibility, FCollisionShape::MakeBox(Extent), Query);
    }


}

// Create the components and set the initial defaults.
AAllyConvoyCoordinator::AAllyConvoyCoordinator()
{
    bReplicates = true;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickGroup = TG_PrePhysics;
}


// Set up the component or actor when play begins.
void AAllyConvoyCoordinator::BeginPlay()
{
    Super::BeginPlay();
    if (!HasAuthority())
    {
        SetActorTickEnabled(false);
        return;
    }
    TSet<APawn*> Added;
    for (APawn* Vehicle : Vehicles)
    {
        if (!Alive(Vehicle) || Added.Contains(Vehicle)) continue;
        if (Vehicle->IsPlayerControlled())
        {
            UE_LOG(LogTemp, Warning, TEXT("Convoy %s: %s is player-controlled; remove it from Vehicles."), *GetName(), *Vehicle->GetName());
            continue;
        }
        Added.Add(Vehicle);
        FAllyConvoyMemberState& Member = Members.AddDefaulted_GetRef();
        Member.Vehicle = Vehicle;
    }
}


// Replace the convoy route and reset its prepared navigation state.
void AAllyConvoyCoordinator::SetConvoyRoute(const TArray<FVector>& Points)
{
    if (!HasAuthority()) return;

    for (FAllyConvoyMemberState& Member : Members) ReleaseControl(Member);
    RoutePoints = Points;
    bRouteReady = false;
    RouteDistances.Reset();
    NextBootstrapTime = 0.0;
}


// Read, clean, and measure the shared convoy route.
bool AAllyConvoyCoordinator::PrepareRoute()
{
    if (RoutePoints.Num() < 2)
    {
        for (const FAllyConvoyMemberState& Member : Members)
        {
            APawn* Vehicle = Member.Vehicle.Get();
            if (Alive(Vehicle))
            {
                // Reuse the route prepared by BP_AllyAIController.OnPossess.
                if (!AllyVehicleBridge::ReadRoute(Vehicle->GetController(), RoutePoints)) return false;

                break;
            }
        }
    }
    TArray<FVector> Clean;
    for (const FVector& Point : RoutePoints)
    {
        if (Point.ContainsNaN()) return false;

        if (Clean.IsEmpty() || FVector::Dist2D(Point, Clean.Last()) > 1.0) Clean.Add(Point);
    }
    if (Clean.Num() < 2) return false;

    RoutePoints = MoveTemp(Clean);
    RouteDistances = {0.0};
    for (int32 Index = 1; Index < RoutePoints.Num(); ++Index)
    {
        RouteDistances.Add(RouteDistances.Last() + FVector::Dist2D(RoutePoints[Index - 1], RoutePoints[Index]));
    }
    if (RouteDistances.Last() < 1.0) return false;

    bRouteReady = true;
    for (FAllyConvoyMemberState& Member : Members)
    {
        Member.RouteSegment = 0;
        Member.Progress = 0.0;
        Member.Path.Reset();
        Member.NextRepathTime = 0.0;
        if (Alive(Member.Vehicle.Get())) UpdateProgress(Member, true);
    }
    return true;
}


// Pause the vehicle controller and hand driving commands to the convoy.
// The original controller tick and speed limit are saved for later restoration.
bool AAllyConvoyCoordinator::TakeControl(FAllyConvoyMemberState& Member)
{
    APawn* Vehicle = Member.Vehicle.Get();
    if (!Alive(Vehicle) || Vehicle->IsPlayerControlled()) return false;

    AController* Controller = Vehicle->GetController();
    if (!Controller) return false;

    if (Vehicle->ActorHasTag(TEXT("AllyConvoyControlled"))) return false;

    Member.OriginalMaxSpeed = AllyVehicleBridge::GetSpeedLimit(Vehicle);
    if (!FMath::IsFinite(Member.OriginalMaxSpeed) || Member.OriginalMaxSpeed <= 0.0
        || !AllyVehicleBridge::Drive(Vehicle, 0.0, 0.0, true))
    {
        if (!Member.bReportedControlFailure)
        {
            UE_LOG(LogTemp, Error, TEXT("Convoy: %s needs SetDriveCommand(DriveDirection, Steer, Brake) and numeric MaxSpeed."), *Vehicle->GetName());
            Member.bReportedControlFailure = true;
        }
        return false;
    }
    Member.Controller = Controller;
    Member.bSavedControllerTick = Controller->IsActorTickEnabled();
    if (AAIController* AI = Cast<AAIController>(Controller))
    {
        AI->StopMovement();
        if (UBrainComponent* Brain = AI->GetBrainComponent())
        {
            if (Brain->IsRunning() && !Brain->IsPaused())
            {
                Brain->PauseLogic(TEXT("Ordered convoy driving"));
                Member.bPausedBrain = true;
            }
        }
    }
    Controller->SetActorTickEnabled(false);

    // The native coordinator supplies commands before the existing Blueprint track-force Tick.
    Vehicle->PrimaryActorTick.AddPrerequisite(this, PrimaryActorTick);
    Vehicle->Tags.AddUnique(TEXT("AllyConvoyControlled"));
    Member.bControlled = true;
    return true;
}


// Restore the original controller, speed limit, and driving ownership.
// Previously saved controller and driving settings are restored.
void AAllyConvoyCoordinator::ReleaseControl(FAllyConvoyMemberState& Member)
{
    if (!Member.bControlled) return;

    APawn* Vehicle = Member.Vehicle.Get();
    if (IsValid(Vehicle))
    {
        Vehicle->PrimaryActorTick.RemovePrerequisite(this, PrimaryActorTick);
        Vehicle->Tags.Remove(TEXT("AllyConvoyControlled"));
    }
    if (Alive(Vehicle))
    {
        AllyVehicleBridge::Drive(Vehicle, 0.0, 0.0, true);
        AllyVehicleBridge::SetSpeedLimit(Vehicle, Member.OriginalMaxSpeed);
        if (AController* Controller = Member.Controller.Get())
        {
            Controller->SetActorTickEnabled(Member.bSavedControllerTick);
            if (Member.bPausedBrain)
            {
                if (AAIController* AI = Cast<AAIController>(Controller))
                {
                    if (UBrainComponent* Brain = AI->GetBrainComponent()) Brain->ResumeLogic(TEXT("Convoy released"));
                }
            }
        }
    }
    Member.bControlled = false;
    Member.bPausedBrain = false;
}


// Project a convoy member onto the route and update its progress.
// After initialization, projected route progress is prevented from moving backward.
void AAllyConvoyCoordinator::UpdateProgress(FAllyConvoyMemberState& Member, bool bInitial)
{
    const APawn* Vehicle = Member.Vehicle.Get();
    if (!Vehicle || RoutePoints.Num() < 2) return;

    const FVector Position = Vehicle->GetActorLocation();
    double BestDistance = TNumericLimits<double>::Max();
    double BestProgress = Member.Progress;
    int32 BestSegment = Member.RouteSegment;
    const int32 First = bInitial ? 0 : FMath::Max(0, Member.RouteSegment - 1);
    const int32 Last = bInitial ? RoutePoints.Num() - 2 : FMath::Min(RoutePoints.Num() - 2, Member.RouteSegment + 32);
    for (int32 Index = First; Index <= Last; ++Index)
    {
        FVector Segment = RoutePoints[Index + 1] - RoutePoints[Index];
        Segment.Z = 0.0;
        FVector Offset = Position - RoutePoints[Index];
        Offset.Z = 0.0;
        const double T = FMath::Clamp(FVector::DotProduct(Offset, Segment) / FMath::Max(Segment.SizeSquared(), 1.0), 0.0, 1.0);
        const double Distance = (Offset - Segment * T).SizeSquared();
        if (Distance < BestDistance)
        {
            BestDistance = Distance;
            BestSegment = Index;
            BestProgress = RouteDistances[Index] + T * Segment.Size();
        }
    }
    Member.Progress = bInitial ? BestProgress : FMath::Max(Member.Progress, BestProgress);
    Member.RouteSegment = BestSegment;
}


// Interpolate the world position at a requested route distance.
FVector AAllyConvoyCoordinator::RoutePosition(double Distance) const
{
    Distance = FMath::Clamp(Distance, 0.0, RouteDistances.Last());
    for (int32 Index = 1; Index < RouteDistances.Num(); ++Index)
    {
        if (Distance <= RouteDistances[Index])
        {
            const double T = (Distance - RouteDistances[Index - 1])
                / FMath::Max(1.0, RouteDistances[Index] - RouteDistances[Index - 1]);
            return FMath::Lerp(RoutePoints[Index - 1], RoutePoints[Index], T);
        }
    }
    return RoutePoints.Last();
}


// Find a complete navigation path that respects the convoy stop line.
bool AAllyConvoyCoordinator::BuildPath(FAllyConvoyMemberState& Member, double GoalProgress, double MaximumProgress)
{
    APawn* Vehicle = Member.Vehicle.Get();
    UNavigationSystemV1* Navigation = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
    if (!Vehicle || !Navigation) return false;

    ANavigationData* Data = Navigation->GetDefaultNavDataInstance(FNavigationSystem::DontCreate);
    if (!Data) return false;

    FNavLocation Start;
    if (!Navigation->ProjectPointToNavigation(Vehicle->GetActorLocation(), Start, FVector(150.0, 150.0, 1000.0), Data)) return false;

    Member.PathHeight = Vehicle->GetActorLocation().Z - Start.Location.Z;

    // A goal can be inside a fresh wreck. Search ahead within the predecessor's stop line.
    for (int32 Attempt = 0; Attempt < 8; ++Attempt)
    {
        const double CandidateProgress = FMath::Min(MaximumProgress, GoalProgress + Attempt * 600.0);
        FNavLocation Goal;
        if (Navigation->ProjectPointToNavigation(RoutePosition(CandidateProgress), Goal, FVector(100.0, 100.0, 1000.0), Data))
        {
            UNavigationPath* Path = UNavigationSystemV1::FindPathToLocationSynchronously(this, Start.Location, Goal.Location, Data);
            if (Path && Path->IsValid() && !Path->IsPartial() && Path->PathPoints.Num() >= 2)
            {
                Member.Path = Path->PathPoints;
                Member.PathIndex = 1;
                return true;
            }
        }
        if (CandidateProgress >= MaximumProgress) break;
    }
    Member.Path.Reset();
    return false;
}


// Compute braking, steering, and speed commands for a convoy member.
// Spacing, navigation and obstacle checks are combined before sending drive commands.
void AAllyConvoyCoordinator::DriveMember(FAllyConvoyMemberState& Member, const FAllyConvoyMemberState* Front, double Now)
{
    APawn* Vehicle = Member.Vehicle.Get();
    if (!Alive(Vehicle)) return;

    const auto Brake = [Vehicle]() { AllyVehicleBridge::Drive(Vehicle, 0.0, 0.0, true); };
    const APawn* FrontVehicle = Front ? Front->Vehicle.Get() : nullptr;
    const double Spacing = FrontVehicle
        ? FMath::Max(CenterSpacing, HalfSize(Vehicle).Size2D() + HalfSize(FrontVehicle).Size2D() + 150.0) : 0.0;

    // Keep a safe gap behind the vehicle ahead.
    const double MaximumProgress = Front ? AllyConvoyRules::AllowedProgress(Front->Progress, Spacing) : RouteDistances.Last();
    const double Available = MaximumProgress - Member.Progress;
    const double Speed = Vehicle->GetVelocity().Size2D();
    const double StopDistance = StopBuffer + Speed * Speed / (2.0 * FMath::Max(BrakeDeceleration, 1.0));
    if (Available <= StopDistance)
    {
        Brake();
        return;
    }
    const double GoalProgress = FMath::Min(MaximumProgress, Member.Progress + FMath::Max(100.0, LookAhead));
    if (Now >= Member.NextRepathTime)
    {
        BuildPath(Member, GoalProgress, MaximumProgress);
        Member.NextRepathTime = Now + FMath::Max(0.1, RepathInterval);
    }
    if (Member.Path.Num() < 2)
    {
        Brake();
        return;
    }
    while (Member.PathIndex < Member.Path.Num() - 1
        && FVector::Dist2D(Vehicle->GetActorLocation(), Member.Path[Member.PathIndex]) < 80.0)
    {
        ++Member.PathIndex;
    }

    // Follow the current navigation path.
    FVector Goal = Member.Path[Member.PathIndex];
    Goal.Z += Member.PathHeight;
    FVector Direction = (Goal - Vehicle->GetActorLocation()).GetSafeNormal2D();
    const FVector CurrentForward = Forward(Vehicle);
    const double Angle = FMath::RadiansToDegrees(FMath::Atan2(
        CurrentForward.X * Direction.Y - CurrentForward.Y * Direction.X,
        FVector::DotProduct(CurrentForward, Direction)));
    const double Steering = FMath::Clamp(Angle / 45.0, -1.0, 1.0);
    FHitResult Hit;
    const double ProbeDistance = FMath::Min(FVector::Dist2D(Vehicle->GetActorLocation(), Goal), FMath::Max(150.0, Speed * 1.2));
    const bool bTurning = FMath::Abs(Angle) > FMath::Clamp(TurnInPlaceAngle, 1.0, 90.0);
    bool bBlocked = false;
    if (bTurning)
    {
        // Check the complete angular interval; an elongated hull can clip an obstacle halfway through a turn.
        for (int32 Step = 1; Step <= 3 && !bBlocked; ++Step)
        {
            bBlocked = SweepVehicle(Vehicle, Vehicle->GetActorLocation(), Hit, FMath::Sign(Angle) * Step * 10.0);
        }
    }
    else bBlocked = SweepVehicle(Vehicle, Vehicle->GetActorLocation() + CurrentForward * ProbeDistance, Hit);
    if (bBlocked)
    {
        Brake();
        Member.NextRepathTime = FMath::Min(Member.NextRepathTime, Now + 0.15);
        return;
    }
    double SpeedLimit = Member.OriginalMaxSpeed;
    if (Front)
    {
        const double FrontSpeed = FrontVehicle ? FrontVehicle->GetVelocity().Size2D() : 0.0;
        SpeedLimit = FMath::Min(SpeedLimit, FrontSpeed + FMath::Max(0.0, Available - StopBuffer) * 0.5);
    }
    SpeedLimit = FMath::Min(SpeedLimit, FMath::Max(20.0, Available * 0.75));

    // Apply the final speed and steering commands.
    AllyVehicleBridge::SetSpeedLimit(Vehicle, FMath::Max(10.0, SpeedLimit));
    AllyVehicleBridge::Drive(Vehicle, bTurning ? 0.0 : 1.0, Steering, false);
    if (bShowDebug)
    {
        for (int32 Index = Member.PathIndex; Index < Member.Path.Num(); ++Index)
        {
            const FVector From = Index == Member.PathIndex ? Vehicle->GetActorLocation()
                : Member.Path[Index - 1] + FVector(0.0, 0.0, Member.PathHeight);
            DrawDebugLine(GetWorld(), From, Member.Path[Index] + FVector(0.0, 0.0, Member.PathHeight),
                Front ? FColor::Green : FColor::Cyan, false, 0.1f, 0, 4.0f);
        }
    }
}


// Update movement and gameplay state for the current frame.
void AAllyConvoyCoordinator::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!HasAuthority() || Members.IsEmpty()) return;

    const double Now = GetWorld()->GetTimeSeconds();
    if (!bRouteReady)
    {
        if (Now < NextBootstrapTime) return;

        NextBootstrapTime = Now + 0.5;
        if (!PrepareRoute())
        {
            if (!bReportedMissingRoute && Now > 5.0)
            {
                UE_LOG(LogTemp, Warning, TEXT("Convoy %s waits for RoutePoints on the first living AI controller. Set its normal Route or call SetConvoyRoute."), *GetName());
                bReportedMissingRoute = true;
            }
            return;
        }
    }
    TArray<bool> Living;
    for (FAllyConvoyMemberState& Member : Members)
    {
        APawn* Vehicle = Member.Vehicle.Get();
        if (Member.bControlled && IsValid(Vehicle) && Member.Controller.Get() != Vehicle->GetController())
        {
            ReleaseControl(Member);
        }
        const bool bAlive = Alive(Vehicle) && !Vehicle->IsPlayerControlled();
        if (!bAlive && Member.bControlled && IsValid(Vehicle) && Vehicle->IsPlayerControlled()) ReleaseControl(Member);
        Living.Add(bAlive);
        if (!bAlive) continue;
        if (!Member.bControlled && !TakeControl(Member)) continue;
        UpdateProgress(Member, false);
    }
    for (int32 Index = 0; Index < Members.Num(); ++Index)
    {
        if (!Living[Index] || !Members[Index].bControlled) continue;
        const int32 Ahead = AllyConvoyRules::PreviousAlive(Living, Index);
        DriveMember(Members[Index], Ahead == INDEX_NONE ? nullptr : &Members[Ahead], Now);
    }
}


// Find the living convoy vehicle immediately ahead.
APawn* AAllyConvoyCoordinator::GetPrecedingVehicle(APawn* Vehicle) const
{
    APawn* Previous = nullptr;
    for (const FAllyConvoyMemberState& Member : Members)
    {
        if (Member.Vehicle.Get() == Vehicle) return Previous;

        if (Alive(Member.Vehicle.Get())) Previous = Member.Vehicle.Get();
    }
    return nullptr;
}


// Clear timers, bindings and temporary state when play ends.
void AAllyConvoyCoordinator::EndPlay(const EEndPlayReason::Type Reason)
{
    for (FAllyConvoyMemberState& Member : Members) ReleaseControl(Member);
    Super::EndPlay(Reason);
}

