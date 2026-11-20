#include "VehicleTrafficAvoidanceComponent.h"

#include "Components/BoxComponent.h"
#include "Components/PrimitiveComponent.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "NavigationData.h"
#include "NavigationPath.h"
#include "NavigationSystem.h"

namespace VehicleTraffic
{
    // Validate a scalar and apply its fallback and lower limit.
    double Safe(double Value, double Fallback, double Minimum)
    {
        return FMath::IsFinite(Value) ? FMath::Max(Value, Minimum) : Fallback;
    }


    // Check all three position coordinates for finite values.
    bool Finite(const FVector& P)
    {
        return FMath::IsFinite(P.X) && FMath::IsFinite(P.Y) && FMath::IsFinite(P.Z);
    }


    // Read collision half extents used for vehicle clearance checks.
    FVector HalfSize(AActor* Vehicle)
    {
        if (const UBoxComponent* Box = Cast<UBoxComponent>(Vehicle->GetRootComponent()))
        {
            return Box->GetScaledBoxExtent();
        }
        if (const UPrimitiveComponent* Root = Cast<UPrimitiveComponent>(Vehicle->GetRootComponent()))
        {
            return Root->CalcBounds(FTransform(FQuat::Identity, FVector::ZeroVector,
                Root->GetComponentScale())).BoxExtent;
        }
        FVector Origin, Extent;
        Vehicle->GetActorBounds(true, Origin, Extent);
        return Extent;
    }


    // Identify pawns or movable physics objects that can obstruct vehicle traffic.
    bool IsTrafficActor(AActor* Actor)
    {
        if (!IsValid(Actor)) return false;

        if (Actor->IsA<APawn>()) return true;

        const UPrimitiveComponent* Root = Cast<UPrimitiveComponent>(Actor->GetRootComponent());
        return Root && (Root->IsSimulatingPhysics()
            || (Root->Mobility == EComponentMobility::Movable
                && Root->GetCollisionObjectType() != ECC_WorldStatic));
    }


    // Compute a normalized direction with its vertical component removed.
    FVector FlatDirection(const FVector& From, const FVector& To)
    {
        FVector Direction = To - From;
        Direction.Z = 0.0;
        return Direction.GetSafeNormal();
    }


    // Convert a horizontal direction to a heading angle in degrees.
    double Yaw(const FVector& Direction)
    {
        return FMath::RadiansToDegrees(FMath::Atan2(Direction.Y, Direction.X));
    }


    // Check intermediate hull orientations for blocking overlaps during a turn.
    bool RotationClear(UWorld* World, AActor* Vehicle, const FVector& Center,
        const FVector& HalfExtent, double FromYaw, double ToYaw)
    {
        const double Delta = FMath::FindDeltaAngleDegrees(FromYaw, ToYaw);
        const int32 Steps = FMath::Clamp(FMath::CeilToInt(FMath::Abs(Delta) / 15.0), 1, 12);
        FCollisionQueryParams Query(SCENE_QUERY_STAT(TrafficRotation), false, Vehicle);
        const FCollisionShape Shape = FCollisionShape::MakeBox(HalfExtent);
        for (int32 Step = 0; Step <= Steps; ++Step)
        {
            const double Angle = FromYaw + Delta * static_cast<double>(Step) / Steps;
            if (World->OverlapBlockingTestByChannel(Center, FRotator(0.0, Angle, 0.0).Quaternion(),
                ECC_Visibility, Shape, Query)) return false;
        }
        return true;
    }


    // Validate length, turning clearance, and swept collision along a detour corridor.
    bool CorridorClear(UWorld* World, AActor* Vehicle, const TArray<FVector>& Points,
        const FVector& HalfExtent, double HeightOffset, double MaxLength, double& Length)
    {
        Length = 0.0;
        double PreviousYaw = Vehicle->GetActorRotation().Yaw;
        FCollisionQueryParams Query(SCENE_QUERY_STAT(TrafficCorridor), false, Vehicle);
        const FCollisionShape Shape = FCollisionShape::MakeBox(HalfExtent);
        for (int32 I = 1; I < Points.Num(); ++I)
        {
            if (!Finite(Points[I - 1]) || !Finite(Points[I])) return false;

            const FVector Direction = FlatDirection(Points[I - 1], Points[I]);
            if (Direction.IsNearlyZero()) continue;
            Length += FVector::Dist(Points[I - 1], Points[I]);
            if (Length > MaxLength) return false;

            const double SegmentYaw = Yaw(Direction);
            const FVector Start = Points[I - 1] + FVector(0.0, 0.0, HeightOffset);
            const FVector End = Points[I] + FVector(0.0, 0.0, HeightOffset);
            if (!RotationClear(World, Vehicle, Start, HalfExtent, PreviousYaw, SegmentYaw)) return false;

            FHitResult Hit;
            if (World->SweepSingleByChannel(Hit, Start, End,
                FRotator(0.0, SegmentYaw, 0.0).Quaternion(), ECC_Visibility, Shape, Query)) return false;

            PreviousYaw = SegmentYaw;
        }
        return Points.Num() >= 2;
    }


}

// Create the components and set the initial defaults.
UVehicleTrafficAvoidanceComponent::UVehicleTrafficAvoidanceComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}


// Clear observed traffic, detour geometry, timing, and avoidance state.
void UVehicleTrafficAvoidanceComponent::ResetAvoidance()
{
    State = EVehicleTrafficState::Clear;
    ObservedVehicle.Reset();
    BlockingActor.Reset();
    DetourPoints.Reset();
    DetourPointIndex = 0;
    RejoinRouteIndex = INDEX_NONE;
    BlockedSince = -1.0;
    NextAttemptTime = 0.0;
    bDetourActive = false;
    bPreparedDetour = false;
    bRollingDetour = false;
    PreparedAt = -1.0;
    NextPreparationTime = 0.0;
    PreviousSampleTime = -1.0;
    TimeToObstacle = -1.0;
}


// Clear timers, bindings and temporary state when play ends.
void UVehicleTrafficAvoidanceComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    ResetAvoidance();
    Super::EndPlay(EndPlayReason);
}


// Track the blocking actor and start the waiting interval.
void UVehicleTrafficAvoidanceComponent::RecordBlockage(AActor* Blocker, double Now)
{
    // Start a fresh waiting interval when the blocking actor changes.
    if (BlockingActor.Get() != Blocker || BlockedSince < 0.0)
    {
        BlockingActor = Blocker;
        BlockedSince = Now;
        NextAttemptTime = Now + VehicleTraffic::Safe(WaitBeforeDetour, 2.0, 0.0);
    }
}


// Sweep ahead of the vehicle to find its immediate obstruction.
bool UVehicleTrafficAvoidanceComponent::Probe(AActor* Vehicle, const FVector& Goal, FHitResult& Hit) const
{
    UWorld* World = GetWorld();
    if (!World || !VehicleTraffic::Finite(Goal)) return false;

    const FVector Start = Vehicle->GetActorLocation();
    const FVector Direction = VehicleTraffic::FlatDirection(Start, Goal);
    const double GoalDistance = FVector::Dist2D(Start, Goal);
    if (Direction.IsNearlyZero() || GoalDistance < 1.0) return false;

    const double Distance = FMath::Min(GoalDistance, VehicleTraffic::Safe(LookAheadDistance, 500.0, 100.0));
    FVector End = Start + Direction * Distance;
    const FVector BodyHalf = VehicleTraffic::HalfSize(Vehicle);

    // Keep the probe above the navigation surface on sloped segments.
    const double HeightOffset = bDetourActive ? DetourHeightOffset : FMath::Max(BodyHalf.Z, 30.0);
    End.Z = FMath::Lerp(Start.Z, Goal.Z + HeightOffset, Distance / GoalDistance);
    const double Margin = VehicleTraffic::Safe(BodyClearance, 25.0, 0.0);
    const FVector ShapeHalf(FMath::Max(BodyHalf.X, 30.0) + Margin,
        FMath::Max(BodyHalf.Y, 30.0) + Margin, 15.0);
    FCollisionQueryParams Query(SCENE_QUERY_STAT(TrafficProbe), false, Vehicle);
    return World->SweepSingleByChannel(Hit, Start, End,
        FRotator(0.0, VehicleTraffic::Yaw(Direction), 0.0).Quaternion(), ECC_Visibility,
        FCollisionShape::MakeBox(ShapeHalf), Query);
}


// Sweep upcoming route segments to predict an obstruction before contact.
bool UVehicleTrafficAvoidanceComponent::ProbeFuture(AActor* Vehicle,
    const TArray<FVector>& RoutePoints, int32 RouteTargetIndex,
    const TArray<FVector>& NavigationPoints, int32 NavigationPointIndex,
    double Distance, FHitResult& Hit, double& DistanceToHit, FVector& HitDirection) const
{
    UWorld* World = GetWorld();
    if (!World) return false;

    const FVector Half = VehicleTraffic::HalfSize(Vehicle);
    const double Margin = VehicleTraffic::Safe(BodyClearance, 25.0, 0.0);
    const FCollisionShape Shape = FCollisionShape::MakeBox(FVector(
        FMath::Max(Half.X, 30.0) + Margin, FMath::Max(Half.Y, 30.0) + Margin, 15.0));
    FCollisionQueryParams Query(SCENE_QUERY_STAT(TrafficPrediction), false, Vehicle);
    FVector Start = Vehicle->GetActorLocation();
    double Travelled = 0.0;
    const double Height = FMath::Max(Half.Z, 30.0);
    auto ScanSegment = [&](const FVector& GroundGoal) -> int32
        {
            if (!VehicleTraffic::Finite(GroundGoal)) return -1;

            const FVector Direction = VehicleTraffic::FlatDirection(Start, GroundGoal);
            const double Length = FVector::Dist2D(Start, GroundGoal);
            if (Length < 1.0) return 0;

            // The normal driver may still have the point just behind the vehicle for one frame.
            if (Travelled < 1.0 && FVector::DotProduct(Direction, Vehicle->GetActorForwardVector()) < 0.0)
                return 0;
            const double SegmentLength = FMath::Min(Length, Distance - Travelled);
            FVector End = Start + Direction * SegmentLength;
            End.Z = FMath::Lerp(Start.Z, GroundGoal.Z + Height, SegmentLength / Length);
            FHitResult SegmentHit;
            if (World->SweepSingleByChannel(SegmentHit, Start, End,
                FRotator(0.0, VehicleTraffic::Yaw(Direction), 0.0).Quaternion(),
                ECC_Visibility, Shape, Query))
            {
                Hit = SegmentHit;
                DistanceToHit = Travelled + SegmentLength * SegmentHit.Time;
                HitDirection = Direction;
                return 1;
            }
            Travelled += SegmentLength;
            Start = End;
            return Travelled >= Distance - 1.0 ? -1 : 0;
        };

    // Follow the actual remaining navigation path first, including its bends.
    for (int32 I = NavigationPointIndex; NavigationPoints.IsValidIndex(I); ++I)
    {
        const int32 Result = ScanSegment(NavigationPoints[I]);
        if (Result != 0) return Result > 0;
    }

    // Dense route samples must not limit sensing to the nearest 150 cm target.
    // A static obstruction terminates this scan; the normal NavMesh planner handles it.
    const int32 Last = RouteTargetIndex + FMath::Min(64, RoutePoints.Num() - 1 - RouteTargetIndex);
    for (int32 I = RouteTargetIndex + 1; I <= Last; ++I)
    {
        const int32 Result = ScanSegment(RoutePoints[I]);
        if (Result != 0) return Result > 0;
    }
    return false;
}


// Validate and commit a previously prepared bypass route.
bool UVehicleTrafficAvoidanceComponent::ActivatePreparedDetour(AActor* Vehicle,
    AActor* Blocker, int32 RouteTargetIndex, double Now)
{
    if (!bPreparedDetour || !IsValid(Blocker) || PreparedAt < 0.0
        || Now - PreparedAt > VehicleTraffic::Safe(PlanRefreshInterval, 0.5, 0.25) + 0.1
        || FVector::Dist2D(Blocker->GetActorLocation(), PreparedBlockerPosition) > 100.0
        || RejoinRouteIndex < RouteTargetIndex || DetourPoints.Num() < 2) return false;

    // Validate the entry from the CURRENT pose. Never drive back to the position
    // at which the cached plan was calculated.
    TArray<FVector> Remaining;
    Remaining.Add(Vehicle->GetActorLocation() - FVector(0.0, 0.0, DetourHeightOffset));
    int32 First = 1;
    while (First < DetourPoints.Num() - 1
        && FVector::Dist2D(Vehicle->GetActorLocation(), DetourPoints[First])
        <= VehicleTraffic::Safe(WaypointRadius, 60.0, 20.0)) ++First;
    const FVector Entry = VehicleTraffic::FlatDirection(Vehicle->GetActorLocation(), DetourPoints[First]);
    if (FVector::DotProduct(Entry, Vehicle->GetActorForwardVector()) < 0.25) return false;

    for (int32 I = First; I < DetourPoints.Num(); ++I) Remaining.Add(DetourPoints[I]);
    const FVector Half = VehicleTraffic::HalfSize(Vehicle);
    const double Margin = VehicleTraffic::Safe(BodyClearance, 25.0, 0.0);
    double Length;
    if (!VehicleTraffic::CorridorClear(GetWorld(), Vehicle, Remaining,
        FVector(Half.X + Margin, Half.Y + Margin, 15.0), DetourHeightOffset,
        VehicleTraffic::Safe(MaxDetourLength, 6000.0, 100.0), Length)) return false;

    DetourPoints = MoveTemp(Remaining);
    DetourPointIndex = 1;
    bDetourActive = true;
    bPreparedDetour = false;
    bRollingDetour = true;
    BlockedSince = -1.0;
    BlockingActor.Reset();
    State = EVehicleTrafficState::Detouring;
    return true;
}


// Produce steering and drive commands for the active detour waypoint.
FVehicleTrafficDecision UVehicleTrafficAvoidanceComponent::DriveDetour(AActor* Vehicle) const
{
    FVehicleTrafficDecision Decision;
    Decision.bOverrideDrive = true;
    Decision.State = EVehicleTrafficState::Detouring;
    if (!DetourPoints.IsValidIndex(DetourPointIndex)) return Decision;

    const FVector Direction = VehicleTraffic::FlatDirection(Vehicle->GetActorLocation(), DetourPoints[DetourPointIndex]);
    const double Angle = FMath::FindDeltaAngleDegrees(Vehicle->GetActorRotation().Yaw, VehicleTraffic::Yaw(Direction));
    const double Limit = bRollingDetour ? 70.0 : VehicleTraffic::Safe(TurnInPlaceAngle, 35.0, 1.0);
    Decision.DriveDirection = FMath::Abs(Angle) > Limit ? 0.0 : 1.0;
    Decision.Steer = FMath::Clamp(Angle / VehicleTraffic::Safe(FullSteerAngle, 45.0, 1.0), -1.0, 1.0);
    Decision.bBrake = false;
    return Decision;
}


// Decide which vehicle should wait based on movement and traffic priority.
bool UVehicleTrafficAvoidanceComponent::ShouldYieldTo(AActor* Vehicle, AActor* Blocker) const
{
    UVehicleTrafficAvoidanceComponent* Peer = nullptr;
    if (APawn* Pawn = Cast<APawn>(Blocker))
    {
        if (AController* Controller = Pawn->GetController())
            Peer = Controller->FindComponentByClass<UVehicleTrafficAvoidanceComponent>();
    }
    if (!Peer && IsValid(Blocker)) Peer = Blocker->FindComponentByClass<UVehicleTrafficAvoidanceComponent>();
    if (!Peer || Peer == this || Peer->ObservedVehicle.Get() != Blocker) return false;

    if (Peer->bDetourActive) return true;

    const bool bMutualBlock = Peer->BlockingActor.Get() == Vehicle;

    // Deterministic server-side tie-break: only one of a blocked pair starts a manoeuvre.
    return bMutualBlock && Vehicle->GetUniqueID() > Blocker->GetUniqueID();
}


// Generate and score navigation bypasses around the blocking actor.
// Candidates must satisfy hull clearance, path length and route-rejoin checks.
bool UVehicleTrafficAvoidanceComponent::BuildDetour(AActor* Vehicle, AActor* Blocker,
    const TArray<FVector>& RoutePoints, int32 RouteTargetIndex, const FVector& Forward, double RollingSpeed)
{
    UWorld* World = GetWorld();
    UNavigationSystemV1* Nav = World ? FNavigationSystem::GetCurrent<UNavigationSystemV1>(World) : nullptr;
    ANavigationData* Data = Nav ? Nav->GetDefaultNavDataInstance(FNavigationSystem::DontCreate) : nullptr;
    if (!Data || !IsValid(Blocker) || !RoutePoints.IsValidIndex(RouteTargetIndex) || Forward.IsNearlyZero()) return false;

    const FVector Extent(100.0, 100.0, 500.0);
    FNavLocation NavStart;
    if (!Nav->ProjectPointToNavigation(Vehicle->GetActorLocation(), NavStart, Extent, Data)) return false;

    const FVector BodyHalf = VehicleTraffic::HalfSize(Vehicle);
    if (!VehicleTraffic::Finite(BodyHalf) || BodyHalf.X <= 0.0 || BodyHalf.Y <= 0.0) return false;

    const double Margin = VehicleTraffic::Safe(BodyClearance, 25.0, 0.0);
    const double Radius = FVector2D(BodyHalf.X + Margin, BodyHalf.Y + Margin).Size();
    const FVector SweepHalf(BodyHalf.X + Margin, BodyHalf.Y + Margin, 15.0);
    const double HeightOffset = Vehicle->GetActorLocation().Z - NavStart.Location.Z;
    FVector BlockCenter, BlockExtent;
    if (UPrimitiveComponent* Root = Cast<UPrimitiveComponent>(Blocker->GetRootComponent()))
    {
        Root->UpdateBounds();
        BlockCenter = Root->Bounds.Origin;
        BlockExtent = Root->Bounds.BoxExtent;
    }
    else Blocker->GetActorBounds(true, BlockCenter, BlockExtent);
    if (!VehicleTraffic::Finite(BlockCenter) || !VehicleTraffic::Finite(BlockExtent)) return false;

    const FVector Right = FVector::CrossProduct(FVector::UpVector, Forward).GetSafeNormal();
    const double AlongHalf = FMath::Abs(Forward.X) * BlockExtent.X + FMath::Abs(Forward.Y) * BlockExtent.Y;
    const double SideHalf = FMath::Abs(Right.X) * BlockExtent.X + FMath::Abs(Right.Y) * BlockExtent.Y;
    const double AlongOffset = AlongHalf + Radius + 75.0;
    const double SideOffset = SideHalf + Radius + 100.0;
    const int32 Last = RouteTargetIndex + FMath::Min(FMath::Clamp(RejoinSearchAhead, 1, 64),
        RoutePoints.Num() - 1 - RouteTargetIndex);
    const double LengthLimit = VehicleTraffic::Safe(MaxDetourLength, 6000.0, 100.0);
    double BestScore = TNumericLimits<double>::Max();
    TArray<FVector> BestPoints;
    int32 BestRejoin = INDEX_NONE;
    int32 GoalsTried = 0;

    for (int32 GoalIndex = RouteTargetIndex; GoalIndex <= Last && GoalsTried < 4; ++GoalIndex)
    {
        if (!VehicleTraffic::Finite(RoutePoints[GoalIndex])) continue;

        // Rejoin beyond the blocked vehicle, not at a point inside its footprint.
        const double RecoveryDistance = FMath::Max(100.0, RollingSpeed * 2.0);
        if (FVector::DotProduct(RoutePoints[GoalIndex] - BlockCenter, Forward) < AlongOffset + RecoveryDistance) continue;
        FNavLocation NavGoal;
        if (!Nav->ProjectPointToNavigation(RoutePoints[GoalIndex], NavGoal, Extent, Data)) continue;
        ++GoalsTried;
        for (int32 Side = 1; Side >= -1; Side -= 2)
        {
            const FVector RawA = BlockCenter - Forward * AlongOffset + Right * SideOffset * Side;
            const FVector RawB = BlockCenter + Forward * AlongOffset + Right * SideOffset * Side;
            FNavLocation A, B;
            if (!Nav->ProjectPointToNavigation(RawA, A, Extent, Data)
                || !Nav->ProjectPointToNavigation(RawB, B, Extent, Data)) continue;
            const FVector Goals[] = { A.Location, B.Location, NavGoal.Location };
            TArray<FVector> Points;
            Points.Add(NavStart.Location);
            bool bComplete = true;
            for (const FVector& Goal : Goals)
            {
                if (FVector::DistSquared(Points.Last(), Goal) < 1.0) continue;
                UNavigationPath* Path = UNavigationSystemV1::FindPathToLocationSynchronously(
                    World, Points.Last(), Goal, Data, nullptr);
                if (!IsValid(Path) || !Path->IsValid() || Path->IsPartial() || Path->PathPoints.Num() < 2)
                {
                    bComplete = false;
                    break;
                }
                for (int32 I = 1; I < Path->PathPoints.Num(); ++I) Points.Add(Path->PathPoints[I]);
            }
            double Length = 0.0;
            if (!bComplete || !VehicleTraffic::CorridorClear(World, Vehicle, Points,
                SweepHalf, HeightOffset, LengthLimit, Length)) continue;
            const double Score = Length + (Side < 0 ? VehicleTraffic::Safe(PreferRightSideCost, 100.0, 0.0) : 0.0);
            if (Score < BestScore)
            {
                BestScore = Score;
                BestPoints = MoveTemp(Points);
                BestRejoin = GoalIndex;
            }
        }
    }
    if (BestRejoin == INDEX_NONE) return false;

    DetourPoints = MoveTemp(BestPoints);
    DetourPointIndex = 1;
    RejoinRouteIndex = BestRejoin;
    DetourHeightOffset = HeightOffset;
    bDetourActive = true;
    BlockedSince = -1.0;
    BlockingActor.Reset();
    State = EVehicleTrafficState::Detouring;
    return true;
}


// Render the prepared or active traffic avoidance path.
void UVehicleTrafficAvoidanceComponent::DrawDetour() const
{
    if (!bShowAvoidancePath || !GetWorld() || (!bDetourActive && !bPreparedDetour)) return;

    const FVector Offset(0.0, 0.0, DetourHeightOffset + 15.0);
    for (int32 I = 1; I < DetourPoints.Num(); ++I)
        DrawDebugLine(GetWorld(), DetourPoints[I - 1] + Offset, DetourPoints[I] + Offset,
            bDetourActive ? FColor::Orange : FColor::Yellow, false, 0.0f, 0, 4.0f);
}


// Return a driving decision for the current traffic situation.
// A bypass may be prepared in advance, then committed as a driving override.
FVehicleTrafficDecision UVehicleTrafficAvoidanceComponent::UpdateTrafficAvoidance(
    AActor* Vehicle, const TArray<FVector>& RoutePoints, int32 RouteTargetIndex,
    const TArray<FVector>& NavigationPoints, int32 NavigationPointIndex,
    bool bFollowingRoute, bool bHasNavigationPath)
{
    FVehicleTrafficDecision Decision;
    Decision.NextRouteTargetIndex = RouteTargetIndex;
    if (!IsValid(Vehicle) || Vehicle->GetWorld() != GetWorld() || !Vehicle->HasAuthority()
        || !bFollowingRoute || !RoutePoints.IsValidIndex(RouteTargetIndex))
    {
        ResetAvoidance();
        return Decision;
    }
    if (ObservedVehicle.Get() != Vehicle)
    {
        ResetAvoidance();
        ObservedVehicle = Vehicle;
    }
    const double Now = GetWorld()->GetTimeSeconds();
    FVector Velocity = Vehicle->GetVelocity();
    const FVector Position = Vehicle->GetActorLocation();
    const double SampleDelta = Now - PreviousSampleTime;
    if (Velocity.SizeSquared2D() < 1.0 && PreviousSampleTime >= 0.0 && SampleDelta > 0.001 && SampleDelta < 0.5)
        Velocity = (Position - PreviousVehiclePosition) / SampleDelta;
    PreviousVehiclePosition = Position;
    PreviousSampleTime = Now;
    const double Speed = Velocity.Size2D();
    TimeToObstacle = -1.0;
    const double BaseRadius = VehicleTraffic::Safe(WaypointRadius, 60.0, 20.0);

    // A rolling vehicle must turn toward the next leg before reaching the exact
    // corner; otherwise its finite turn rate makes it orbit that waypoint.
    const double Radius = bRollingDetour
        ? FMath::Max(BaseRadius, FMath::Min(Speed * 0.5, 250.0)) : BaseRadius;
    if (bDetourActive)
    {
        while (DetourPoints.IsValidIndex(DetourPointIndex)
            && FVector::Dist2D(Vehicle->GetActorLocation(), DetourPoints[DetourPointIndex]) <= Radius)
            ++DetourPointIndex;
        if (!DetourPoints.IsValidIndex(DetourPointIndex))
        {
            Decision.bOverrideDrive = true;
            Decision.bAdvanceRoute = true;
            Decision.NextRouteTargetIndex = FMath::Max(RouteTargetIndex, RejoinRouteIndex + 1);

            // Keep rolling when handing back to a later route point.
            const bool bHasNextPoint = RoutePoints.IsValidIndex(Decision.NextRouteTargetIndex);
            Decision.DriveDirection = bHasNextPoint ? 1.0 : 0.0;
            Decision.bBrake = !bHasNextPoint;
            ResetAvoidance();
            ObservedVehicle = Vehicle;
            return Decision;
        }
    }
    else if (!bHasNavigationPath || !NavigationPoints.IsValidIndex(NavigationPointIndex))
    {
        ResetAvoidance();
        ObservedVehicle = Vehicle;
        return Decision;
    }

    // Preparation is separate from the active driver. The existing route driver
    // remains in control until a checked bypass is actually committed.
    if (!bDetourActive && Speed > 50.0)
    {
        const double Horizon = VehicleTraffic::Safe(PlanAheadSeconds, 4.0, 2.0);
        const double Begin = FMath::Min(VehicleTraffic::Safe(BeginDetourSeconds, 2.0, 0.5), Horizon);
        const double LocalDistance = VehicleTraffic::Safe(LookAheadDistance, 500.0, 100.0);
        const double ScanDistance = FMath::Min(FMath::Max(LocalDistance, Speed * Horizon),
            VehicleTraffic::Safe(MaxPredictionDistance, 6000.0, 500.0));
        FHitResult FutureHit;
        double Gap = 0.0;
        FVector Approach;
        if (ProbeFuture(Vehicle, RoutePoints, RouteTargetIndex, NavigationPoints,
            NavigationPointIndex, ScanDistance, FutureHit, Gap, Approach)
            && VehicleTraffic::IsTrafficActor(FutureHit.GetActor()))
        {
            AActor* Blocker = FutureHit.GetActor();
            const double Closing = FVector::DotProduct(Velocity - Blocker->GetVelocity(), Approach);
            TimeToObstacle = Closing > 1.0 ? Gap / Closing : -1.0;
            if ((TimeToObstacle >= 0.0 && TimeToObstacle <= Horizon) || Gap <= LocalDistance)
            {
                if (BlockingActor.Get() != Blocker)
                {
                    bPreparedDetour = false;
                    NextPreparationTime = 0.0;
                    BlockedSince = Now;
                }
                BlockingActor = Blocker;
                const bool bYield = ShouldYieldTo(Vehicle, Blocker);
                const double Refresh = VehicleTraffic::Safe(PlanRefreshInterval, 0.5, 0.25);
                if (!bYield && Now >= NextPreparationTime)
                {
                    NextPreparationTime = Now + Refresh;
                    bPreparedDetour = BuildDetour(Vehicle, Blocker, RoutePoints, RouteTargetIndex, Approach, Speed);
                    bDetourActive = false;
                    BlockingActor = Blocker;
                    PreparedAt = bPreparedDetour ? Now : -1.0;
                    PreparedBlockerPosition = Blocker->GetActorLocation();
                }

                // A wide/slow vehicle needs more distance for a rolling lane change
                // than the nominal two-second trigger. Begin early in that case.
                FVector BlockOrigin, BlockExtent;
                Blocker->GetActorBounds(true, BlockOrigin, BlockExtent);
                const FVector Half = VehicleTraffic::HalfSize(Vehicle);
                const double Margin = VehicleTraffic::Safe(BodyClearance, 25.0, 0.0);
                const double Footprint = FVector2D(Half.X + Margin, Half.Y + Margin).Size();
                const FVector Right = FVector::CrossProduct(FVector::UpVector, Approach);
                const double SideHalf = FMath::Abs(Right.X) * BlockExtent.X + FMath::Abs(Right.Y) * BlockExtent.Y;
                const double RollingDistance = (SideHalf + Footprint + 100.0)
                    / FMath::Tan(FMath::DegreesToRadians(25.0)) + Footprint + 75.0;
                const bool bCommit = (TimeToObstacle >= 0.0 && TimeToObstacle <= Begin) || Gap <= RollingDistance;
                if (!bYield && bCommit && ActivatePreparedDetour(Vehicle, Blocker, RouteTargetIndex, Now))
                {
                    DrawDetour();
                    return DriveDetour(Vehicle);
                }
                const double EmergencyDistance = FMath::Max(LocalDistance, Speed * 0.75);
                if (Gap <= EmergencyDistance)
                {
                    State = bYield ? EVehicleTrafficState::Yielding : EVehicleTrafficState::NoSpace;
                    Decision.bOverrideDrive = true;
                }
                else
                {
                    State = EVehicleTrafficState::Preparing;
                    Decision.bBrake = false;
                }
                Decision.State = State;
                DrawDetour();
                return Decision;
            }
        }

        // The player has left the corridor: discard the proposal and continue normally.
        bPreparedDetour = false;
        PreparedAt = -1.0;
        NextPreparationTime = 0.0;
    }
    const FVector Goal = bDetourActive ? DetourPoints[DetourPointIndex] : NavigationPoints[NavigationPointIndex];
    const FVector Direction = VehicleTraffic::FlatDirection(Vehicle->GetActorLocation(), Goal);
    if (Direction.IsNearlyZero()) return Decision;

    FHitResult Hit;
    if (Probe(Vehicle, Goal, Hit) && IsValid(Hit.GetActor()))
    {
        AActor* Blocker = Hit.GetActor();
        if (!bDetourActive && !VehicleTraffic::IsTrafficActor(Blocker))
        {
            ResetAvoidance();
            ObservedVehicle = Vehicle;
            return Decision;
        }
        RecordBlockage(Blocker, Now);
        Decision.bOverrideDrive = true;
        if (ShouldYieldTo(Vehicle, Blocker)) State = EVehicleTrafficState::Yielding;
        else if (!bRollingDetour && Now - BlockedSince < VehicleTraffic::Safe(WaitBeforeDetour, 2.0, 0.0)) State = EVehicleTrafficState::Waiting;
        else if (Now >= NextAttemptTime)
        {
            NextAttemptTime = Now + VehicleTraffic::Safe(RetryInterval, 1.0, 0.25);
            if (!BuildDetour(Vehicle, Blocker, RoutePoints, RouteTargetIndex, Direction))
                State = EVehicleTrafficState::NoSpace;
        }
        Decision.State = State;
        DrawDetour();
        return Decision;
    }
    BlockingActor.Reset();
    BlockedSince = -1.0;
    NextAttemptTime = 0.0;
    if (bDetourActive)
    {
        State = EVehicleTrafficState::Detouring;
        DrawDetour();
        return DriveDetour(Vehicle);
    }
    State = EVehicleTrafficState::Clear;
    return Decision;
}

