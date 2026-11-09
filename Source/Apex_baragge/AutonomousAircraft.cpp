#include "AutonomousAircraft.h"
#include "EnemyAircraftMissile.h"
#include "Kismet/GameplayStatics.h"
#include "Components/ArrowComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"

AAutonomousAircraft::AAutonomousAircraft()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickGroup = TG_PrePhysics;
    bReplicates = true;
    SetReplicateMovement(true);
    SetNetUpdateFrequency(30.0f);
    AutoPossessAI = EAutoPossessAI::Disabled;
    FlightBody = CreateDefaultSubobject<UBoxComponent>(TEXT("FlightBody"));
    SetRootComponent(FlightBody);
    FlightBody->SetBoxExtent(FVector(650.0, 550.0, 140.0));
    FlightBody->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    FlightBody->SetCollisionObjectType(ECC_Pawn);
    FlightBody->SetCollisionResponseToAllChannels(ECR_Block);
    FlightBody->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    FlightBody->SetSimulatePhysics(false);
    FlightBody->SetGenerateOverlapEvents(false);
    FlightBody->SetCanEverAffectNavigation(false);
    VisualRoot = CreateDefaultSubobject<USceneComponent>(TEXT("VisualRoot"));
    VisualRoot->SetupAttachment(FlightBody);
    AircraftStaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AircraftStaticMesh"));
    AircraftStaticMesh->SetupAttachment(VisualRoot);
    AircraftStaticMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    AircraftStaticMesh->SetCanEverAffectNavigation(false);
    ForwardArrow = CreateDefaultSubobject<UArrowComponent>(TEXT("ForwardArrow"));
    ForwardArrow->SetupAttachment(FlightBody);
    ForwardArrow->ArrowSize = 5.0f;
    MissileLaunchPoint = CreateDefaultSubobject<UArrowComponent>(TEXT("MissileLaunchPoint"));
    MissileLaunchPoint->SetupAttachment(FlightBody);
    MissileLaunchPoint->SetRelativeLocation(FVector(FlightBody->GetUnscaledBoxExtent().X + 100.0, 0.0, 0.0));
    MissileLaunchPoint->ArrowColor = FColor::Orange;
    MissileLaunchPoint->ArrowSize = 2.0f;
    MissileLaunchPoint->SetHiddenInGame(true);
    Tags.AddUnique(TEXT("EnemyAirTarget"));
}

void AAutonomousAircraft::ConfigureMission(const FTransform& Area, const FVector& Extent,
    const FVector& ReturnPoint, double Seconds, int32 Seed)
{
    if (HasActorBegunPlay()) return;
    PatrolTransform = Area;
    PatrolHalfExtent = Extent.GetAbs().ComponentMax(FVector(1.0));
    DespawnPosition = ReturnPoint;
    PatrolDuration = FMath::IsFinite(Seconds) ? FMath::Max(Seconds, 1.0) : 120.0;
    RouteRandom.Initialize(Seed);
    ManeuverRandom.Initialize(Seed ^ 0x51A17);
    bMissionConfigured = true;
}

void AAutonomousAircraft::BeginPlay()
{
    Super::BeginPlay();
    if (!HasAuthority())
    {
        SetActorTickEnabled(false);
        return;
    }
    // FlightBody collision sweeps and this solver own motion; Chaos must not integrate it again.
    FlightBody->SetSimulatePhysics(false);
    FlightBody->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    if (!bMissionConfigured)
    {
        PatrolTransform = FTransform(FRotator::ZeroRotator, GetActorLocation());
        DespawnPosition = GetActorLocation() - GetActorForwardVector() * 200000.0;
        RouteRandom.Initialize(GetUniqueID());
        ManeuverRandom.Initialize(GetUniqueID());
    }
    ApplySortieProfile();
    ApproachHeightVariationMeters = ManeuverRandom.FRandRange(-25.0, 25.0);
    MissilesRemaining = FMath::Max(MissilesPerSortie, 0);
    PatrolFlightSettings = FlightSettings;
    const double Gravity = FMath::Max(FMath::Abs(GetWorld()->GetGravityZ()) * 0.01, 0.01);
    if (bMissionConfigured)
    {
        const FVector WorldExtent = PatrolHalfExtent * PatrolTransform.GetScale3D().GetAbs();
        const double Bank = FMath::DegreesToRadians(FMath::Clamp(FlightSettings.MaxBankDegrees, 5.0, 70.0));
        const double TurnRadiusM = FMath::Min(WorldExtent.X, WorldExtent.Y) * 0.004;
        const double MaxPatrolSpeed = FMath::Sqrt(Gravity * FMath::Tan(Bank) * TurnRadiusM);
        const double Lift = FAircraftFlightModel::LiftCoefficient(FMath::DegreesToRadians(
            FMath::Clamp(FlightSettings.StallAngleDegrees - 4.0, 1.0, 30.0)), FlightSettings);
        const double SafeLiftSpeed = FMath::Sqrt(2.0 * FMath::Max(FlightSettings.MassKg, 1.0) * Gravity
            / FMath::Max(FlightSettings.AirDensityKgM3 * FlightSettings.WingAreaM2 * Lift * FMath::Cos(Bank), 1.0));
        const double MinPatrolSpeed = FMath::Max(FlightSettings.MinimumControlSpeedMps * 1.15, SafeLiftSpeed * 1.15);
        PatrolFlightSettings.CruiseSpeedMps = FMath::Min(FlightSettings.CruiseSpeedMps,
            FMath::Max(MaxPatrolSpeed, MinPatrolSpeed));
        if (MaxPatrolSpeed < MinPatrolSpeed)
        {
            // In a tight box, use the extra bank that the wing can sustain at patrol speed.
            const double AvailableLift = 0.5 * FlightSettings.AirDensityKgM3 * FlightSettings.WingAreaM2 * Lift
                * FMath::Square(PatrolFlightSettings.CruiseSpeedMps);
            const double SustainableBank = FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(
                FlightSettings.MassKg * Gravity / FMath::Max(AvailableLift, 1.0), 0.0, 1.0)));
            PatrolFlightSettings.MaxBankDegrees = FMath::Max(FlightSettings.MaxBankDegrees,
                FMath::Min(SustainableBank, 60.0));
            PatrolFlightSettings.GuidanceLookAheadSeconds = FMath::Min(FlightSettings.GuidanceLookAheadSeconds, 5.0);
            bUsesTightPatrolLimits = true;
        }
    }
    SetLifeSpan(static_cast<float>(FMath::Max(EntryTimeoutSeconds, 10.0)
        + PatrolDuration + FMath::Max(ReturnTimeoutSeconds, 10.0) + 30.0));
    Flight.PositionCm = GetActorLocation();
    Flight.Orientation = GetActorQuat();
    Flight.VelocityMps = GetActorForwardVector() * FMath::Max(PatrolFlightSettings.CruiseSpeedMps, 10.0);
    if (bMissionConfigured)
    {
        const double LiftPerCoefficient = 0.5 * PatrolFlightSettings.AirDensityKgM3
            * PatrolFlightSettings.WingAreaM2 * Flight.VelocityMps.SizeSquared();
        const double RequiredLift = PatrolFlightSettings.MassKg * Gravity;
        const double TrimAlpha = FMath::Clamp((RequiredLift / FMath::Max(LiftPerCoefficient, 1.0)
            - PatrolFlightSettings.LiftAtZeroAlpha) / FMath::Max(PatrolFlightSettings.LiftSlopePerRadian, 0.1),
            -0.05, FMath::DegreesToRadians(FMath::Clamp(PatrolFlightSettings.StallAngleDegrees - 3.0, 2.0, 30.0)));
        Flight.Orientation *= FRotator(FMath::RadiansToDegrees(TrimAlpha), 0.0, 0.0).Quaternion();
    }
    PhaseStartedAt = GetWorld()->GetTimeSeconds();
    const bool bStartsInside = bMissionConfigured && PatrolClearance(Flight.PositionCm) >= 0.0;
    FlightPhase = bStartsInside ? EAirPatrolPhase::Patrolling : EAirPatrolPhase::Entering;
    FVector Entry;
    if (FindEntryPoint(Entry))
    {
        if (bMissionConfigured && !bStartsInside)
        {
            const FVector ToEntry = (Entry - Flight.PositionCm).GetSafeNormal2D();
            const FVector Heading = Flight.VelocityMps.GetSafeNormal2D();
            if (FVector::DotProduct(ToEntry, Heading) < 0.5)
            {
                const double YawCorrection = FMath::FindDeltaAngleDegrees(Heading.Rotation().Yaw, ToEntry.Rotation().Yaw);
                const FQuat Turn(FVector::UpVector, FMath::DegreesToRadians(YawCorrection));
                Flight.Orientation = Turn * Flight.Orientation;
                Flight.VelocityMps = Turn.RotateVector(Flight.VelocityMps);
            }
        }
        PlannedRoute.Add(Entry);
        bFinishingEntryLeg = bStartsInside;
    }
    else if (!bStartsInside)
    {
        const FVector Extent = PatrolHalfExtent * PatrolTransform.GetScale3D().GetAbs();
        UE_LOG(LogTemp, Warning, TEXT("%s: no flyable entry into patrol zone. Spawn: %s; zone center: %s; zone half extent: %s; required terrain clearance: %.0f cm."),
            *GetName(), *Flight.PositionCm.ToCompactString(), *PatrolTransform.GetLocation().ToCompactString(),
            *Extent.ToCompactString(), MinimumGroundClearanceCm);
        CompleteMission();
        return;
    }
    RefreshTerrainClearance();
}

FVector AAutonomousAircraft::GetVelocity() const
{
    return HasAuthority() ? Flight.VelocityMps * 100.0 : Super::GetVelocity();
}

void AAutonomousAircraft::ApplySortieProfile()
{
    switch (SortieProfile)
    {
    case EAircraftSortieProfile::Typhoon:
        MissilesPerSortie = 4;
        FlightSettings.CruiseSpeedMps = 1100.0 / 3.6;
        FlightSettings.TurnSpeedMps = 165.0;
        FlightSettings.MaxThrustNewtons = 125000.0;
        FlightSettings.MaxBankDegrees = 60.0;
        FlightSettings.MaxRollRateDegrees = 60.0;
        FlightSettings.MaxPitchDegrees = 28.0;
        FlightSettings.MaxClimbSpeedMps = 42.0;
        FlightSettings.StallAngleDegrees = 20.0;
        MinimumGroundClearanceCm = 13000.0;
        MinLaunchAltitudeMeters = 350.0;
        break;
    case EAircraftSortieProfile::F18:
        MissilesPerSortie = 6;
        FlightSettings.CruiseSpeedMps = 850.0 / 3.6;
        FlightSettings.TurnSpeedMps = 550.0 / 3.6;
        FlightSettings.MaxThrustNewtons = 95000.0;
        FlightSettings.MaxBankDegrees = 65.0;
        FlightSettings.MaxRollRateDegrees = 80.0;
        FlightSettings.MaxPitchDegrees = 24.0;
        FlightSettings.MaxClimbSpeedMps = 30.0;
        FlightSettings.StallAngleDegrees = 22.0;
        MinimumGroundClearanceCm = 8500.0;
        MinLaunchAltitudeMeters = 75.0;
        MinLaunchRangeMeters = 300.0;
        MaxLaunchRangeMeters = 1400.0;
        break;
    case EAircraftSortieProfile::Drone:
        MissilesPerSortie = 2;
        FlightSettings.MassKg = 1200.0;
        FlightSettings.WingAreaM2 = 18.0;
        FlightSettings.WingSpanM = 20.0;
        FlightSettings.MeanChordM = 1.0;
        FlightSettings.InertiaKgM2 = FVector(12000.0, 10000.0, 18000.0);
        FlightSettings.MaxThrustNewtons = 4500.0;
        FlightSettings.CruiseSpeedMps = 350.0 / 3.6;
        FlightSettings.SpeedLimitMps = 450.0 / 3.6;
        FlightSettings.MinimumControlSpeedMps = 30.0;
        FlightSettings.MaxBankDegrees = 32.0;
        FlightSettings.MaxClimbSpeedMps = 10.0;
        MinimumGroundClearanceCm = 14000.0;
        MinLaunchAltitudeMeters = 125.0;
        MinLaunchRangeMeters = 450.0;
        break;
    case EAircraftSortieProfile::Custom:
        break;
    }
}

bool AAutonomousAircraft::FindEntryPoint(FVector& OutPoint) const
{
    const FVector From = Flight.PositionCm;
    OutPoint = ClampToPatrolZone(From, 0.55);
    if (!bMissionConfigured) return PrepareAirLeg(From, OutPoint);
    const FVector Heading = Flight.Orientation.GetAxisX().GetSafeNormal2D();
    const FVector LocalFrom = PatrolTransform.InverseTransformPosition(From);
    const double EntryHeight = FMath::Clamp(LocalFrom.Z, -PatrolHalfExtent.Z * 0.8, PatrolHalfExtent.Z * 0.8);
    const FVector RayStart(LocalFrom.X, LocalFrom.Y, EntryHeight);
    const FVector RayDirection = PatrolTransform.InverseTransformVector(Heading).GetSafeNormal2D();
    const FVector RayEnd = RayStart + RayDirection * (RayStart.Size2D() + PatrolHalfExtent.Size2D() * 2.0);
    const FVector InnerExtent = PatrolHalfExtent * FVector(0.55, 0.55, 1.0);
    const FBox InnerBox(-InnerExtent, InnerExtent);
    const bool bStartsInside = PatrolClearance(From) >= 0.0;
    const auto IsUsable = [&](FVector& Point)
        {
            return (!bStartsInside || FVector::DistSquared2D(From, Point) > FMath::Square(25000.0))
                && PrepareAirLeg(From, Point) && PatrolClearance(Point) >= 0.0;
        };
    FVector HitPoint, HitNormal;
    float HitTime;
    const bool bRayStartsInside = InnerBox.IsInsideOrOn(RayStart);
    const FVector SegmentStart = bRayStartsInside ? RayEnd : RayStart;
    const FVector SegmentEnd = bRayStartsInside ? RayStart : RayEnd;
    if (FMath::LineExtentBoxIntersection(InnerBox, SegmentStart, SegmentEnd,
        FVector::ZeroVector, HitPoint, HitNormal, HitTime))
    {
        FVector StraightEntry = PatrolTransform.TransformPosition(HitPoint);
        if (IsUsable(StraightEntry))
        {
            OutPoint = StraightEntry;
            return true;
        }
    }

    FVector LocalPreferred = PatrolTransform.InverseTransformPosition(OutPoint);
    LocalPreferred.Z = EntryHeight;
    OutPoint = PatrolTransform.TransformPosition(LocalPreferred);
    const auto CostOf = [&](const FVector& Point)
        {
            const FVector Delta = Point - From;
            return Delta.Size() + (1.0 - FVector::DotProduct(Heading, Delta.GetSafeNormal2D())) * 250000.0;
        };
    double BestCost = IsUsable(OutPoint) ? CostOf(OutPoint) : TNumericLimits<double>::Max();
    constexpr double Offsets[] = { -0.75, 0.0, 0.75 };
    for (const double X : Offsets)
    {
        for (const double Y : Offsets)
        {
            for (const double Z : Offsets)
            {
                FVector Candidate = PatrolTransform.TransformPosition(FVector(X, Y, Z) * PatrolHalfExtent);
                if (!IsUsable(Candidate)) continue;
                const double Cost = CostOf(Candidate);
                if (Cost >= BestCost) continue;
                BestCost = Cost;
                OutPoint = Candidate;
            }
        }
    }
    return BestCost < TNumericLimits<double>::Max();
}

FVector AAutonomousAircraft::ClampToPatrolZone(const FVector& Point, double ExtentFraction) const
{
    FVector Local = PatrolTransform.InverseTransformPosition(Point);
    const FVector Limit = PatrolHalfExtent * ExtentFraction;
    Local = Local.BoundToBox(-Limit, Limit);
    return PatrolTransform.TransformPosition(Local);
}

double AAutonomousAircraft::PatrolClearance(const FVector& Point) const
{
    const FVector Local = PatrolTransform.InverseTransformPosition(Point).GetAbs();
    const FVector Clearance = (PatrolHalfExtent - Local) * PatrolTransform.GetScale3D().GetAbs();
    return Clearance.GetMin();
}

const FAircraftFlightSettings& AAutonomousAircraft::ActiveFlightSettings() const
{
    return FlightPhase == EAirPatrolPhase::Returning ? FlightSettings : PatrolFlightSettings;
}

double AAutonomousAircraft::PredictPatrolClearance(const FVector& Goal, double Horizon, double Gravity) const
{
    FAircraftFlightState Prediction = Flight;
    double MinClearance = TNumericLimits<double>::Max();
    constexpr double PredictionStep = 1.0 / 60.0;
    for (double Time = PredictionStep; Time <= Horizon; Time += PredictionStep)
    {
        if (!FAircraftFlightModel::Step(Prediction, PatrolFlightSettings, Goal, SafeAltitudeCm, Gravity, PredictionStep))
            return -TNumericLimits<double>::Max();
        const double Clearance = PatrolClearance(Prediction.PositionCm);
        if (Clearance < 0.0) return (Time - Horizon) * 100000.0 + Clearance;
        MinClearance = FMath::Min(MinClearance, Clearance);
    }
    return MinClearance;
}

void AAutonomousAircraft::UpdateBoundaryGuidance(const FVector& Goal, double Now, double Gravity)
{
    if (Now < NextBoundaryCheck) return;
    NextBoundaryCheck = Now + 0.5;
    const double Bank = FMath::DegreesToRadians(FMath::Clamp(PatrolFlightSettings.MaxBankDegrees, 5.0, 70.0));
    const double TurnTime = Flight.VelocityMps.Size() / FMath::Max(FMath::Abs(Gravity) * FMath::Tan(Bank), 0.1);
    const double Horizon = FMath::Clamp(TurnTime * 1.5 + 3.0, 8.0, 28.0);
    const double ClearanceBuffer = FMath::Min(PatrolClearance(Flight.PositionCm) * 0.8,
        Flight.VelocityMps.Size() * 100.0);
    double BestClearance = PredictPatrolClearance(Goal, Horizon, Gravity);
    if (BestClearance >= ClearanceBuffer)
    {
        bAvoidingBoundary = false;
        return;
    }
    if (bAvoidingBoundary)
    {
        const double Clearance = PredictPatrolClearance(BoundaryWaypoint, Horizon, Gravity);
        if (Clearance >= ClearanceBuffer) return;
        bAvoidingBoundary = Clearance > BestClearance;
        if (bAvoidingBoundary) BestClearance = Clearance;
    }
    for (int32 Index = 0; Index < 9; ++Index)
    {
        const double Angle = Index * (PI / 4.0);
        const FVector Offset = Index == 8 ? FVector::ZeroVector
            : FVector(FMath::Cos(Angle) * PatrolHalfExtent.X, FMath::Sin(Angle) * PatrolHalfExtent.Y, 0.0) * 0.6;
        FVector Candidate = PatrolTransform.TransformPosition(Offset);
        if (FVector::DistSquared2D(Flight.PositionCm, Candidate) < FMath::Square(20000.0)
            || !PrepareAirLeg(Flight.PositionCm, Candidate) || PatrolClearance(Candidate) < 0.0) continue;
        const double Clearance = PredictPatrolClearance(Candidate, Horizon, Gravity);
        if (Clearance > BestClearance)
        {
            BestClearance = Clearance;
            BoundaryWaypoint = Candidate;
            bAvoidingBoundary = true;
        }
    }
}

double AAutonomousAircraft::GroundHeightAt(const FVector& Location) const
{
    const double TopZ = FMath::Max(Location.Z, PatrolTransform.GetLocation().Z + PatrolHalfExtent.Z) + 200000.0;
    FHitResult Hit;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(AirPatrolGround), false, this);
    if (GetOwner()) Query.AddIgnoredActor(GetOwner());
    const FCollisionObjectQueryParams Objects(ECC_WorldStatic);
    if (GetWorld()->LineTraceSingleByObjectType(Hit, FVector(Location.X, Location.Y, TopZ),
        FVector(Location.X, Location.Y, Location.Z - 2000000.0), Objects, Query)) return Hit.ImpactPoint.Z;
    return -100000000.0;
}

bool AAutonomousAircraft::PrepareAirLeg(const FVector& From, FVector& Goal) const
{
    if (From.ContainsNaN() || Goal.ContainsNaN()) return false;
    const double Clearance = FMath::Max(MinimumGroundClearanceCm, 1000.0);
    double HighGround = -100000000.0;
    for (int32 I = 0; I <= 5; ++I)
        HighGround = FMath::Max(HighGround, GroundHeightAt(FMath::Lerp(From, Goal, I / 5.0)));
    Goal.Z = FMath::Max(Goal.Z, HighGround + Clearance);
    const double ClimbAngle = FMath::RadiansToDegrees(FMath::Atan2(Goal.Z - From.Z,
        FMath::Max(FVector::Dist2D(From, Goal), 1.0)));
    if (ClimbAngle > FMath::Clamp(FlightSettings.MaxPitchDegrees, 5.0, 40.0) - 2.0) return false;
    FHitResult Hit;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(AirPatrolCorridor), false, this);
    if (GetOwner()) Query.AddIgnoredActor(GetOwner());
    const FCollisionObjectQueryParams Objects(ECC_WorldStatic);
    const double Size = FMath::Clamp(FlightBody->GetScaledBoxExtent().GetMax(), 100.0, 3000.0);
    return !GetWorld()->SweepSingleByObjectType(Hit, From, Goal, FQuat::Identity,
        Objects, FCollisionShape::MakeSphere(Size), Query);
}

bool AAutonomousAircraft::ChoosePatrolPoint(FVector& OutPoint)
{
    const FVector From = PlannedRoute.IsEmpty() ? Flight.PositionCm : PlannedRoute.Last();
    const FVector Heading = PlannedRoute.Num() >= 2
        ? (PlannedRoute.Last() - PlannedRoute[PlannedRoute.Num() - 2]).GetSafeNormal2D()
        : Flight.Orientation.GetAxisX().GetSafeNormal2D();
    const FVector Extent = PatrolHalfExtent * PatrolTransform.GetScale3D().GetAbs();
    const double MinLeg = FMath::Min(FMath::Max(50000.0, ActiveFlightSettings().CruiseSpeedMps * 100.0 * 10.0),
        FMath::Min(Extent.X, Extent.Y) * 0.75);
    FVector2D AltitudeBand(-0.60, 0.60);
    if (bMissionConfigured)
    {
        switch (SortieProfile)
        {
        case EAircraftSortieProfile::F18: AltitudeBand = FVector2D(-0.65, -0.25); break;
        case EAircraftSortieProfile::Drone: AltitudeBand = FVector2D(-0.25, 0.25); break;
        case EAircraftSortieProfile::Typhoon: AltitudeBand = FVector2D(0.10, 0.55); break;
        case EAircraftSortieProfile::Custom: break;
        }
    }
    double BestCost = TNumericLimits<double>::Max();
    bool bFound = false;
    for (int32 I = 0; I < 24; ++I)
    {
        FVector Local(RouteRandom.FRandRange(-0.85, 0.85) * PatrolHalfExtent.X,
            RouteRandom.FRandRange(-0.85, 0.85) * PatrolHalfExtent.Y,
            RouteRandom.FRandRange(AltitudeBand.X, AltitudeBand.Y) * PatrolHalfExtent.Z);
        FVector Goal = PatrolTransform.TransformPosition(Local);
        const double Distance = FVector::Dist2D(From, Goal);
        if (Distance < MinLeg) continue;
        const FVector Direction = (Goal - From).GetSafeNormal2D();
        const double Alignment = FVector::DotProduct(Heading, Direction);
        if (!PrepareAirLeg(From, Goal) || (bMissionConfigured && PatrolClearance(Goal) < 0.0)) continue;
        const double Cost = (1.0 - Alignment) * 100000.0 + Distance * 0.15;
        if (Cost < BestCost)
        {
            BestCost = Cost;
            OutPoint = Goal;
            bFound = true;
        }
    }
    return bFound;
}

void AAutonomousAircraft::RequestReturn()
{
    if (!HasAuthority() || FlightPhase == EAirPatrolPhase::Returning || FlightPhase == EAirPatrolPhase::Finished) return;
    ResumePatrol();
    bFinishingEntryLeg = false;
    bAvoidingBoundary = false;
    FlightPhase = EAirPatrolPhase::Returning;
    PhaseStartedAt = GetWorld()->GetTimeSeconds();
    PlannedRoute.Reset();
    FVector Goal = DespawnPosition;
    // A return target may be lifted above terrain; it is a fly-through exit, not a landing.
    if (!PrepareAirLeg(Flight.PositionCm, Goal))
    {
        // Keep a flyable exit direction; timeout guarantees eventual cleanup if blocked.
        Goal = DespawnPosition;
        Goal.Z = FMath::Max(Goal.Z, Flight.PositionCm.Z);
    }
    PlannedRoute.Add(Goal);
}

void AAutonomousAircraft::UpdateMission(double Now)
{
    const double Radius = FMath::Max(20000.0,
        Flight.VelocityMps.Size() * 100.0 * FMath::Max(WaypointLookAheadSeconds, 1.0));
    if (FlightPhase == EAirPatrolPhase::Entering)
    {
        if (Now - PhaseStartedAt > FMath::Max(EntryTimeoutSeconds, 10.0)) { RequestReturn(); return; }
        const bool bEntered = bMissionConfigured ? PatrolClearance(Flight.PositionCm) >= 0.0
            : PlannedRoute.Num() > 0 && FVector::Dist(Flight.PositionCm, PlannedRoute[0]) <= Radius;
        if (bEntered)
        {
            FlightPhase = EAirPatrolPhase::Patrolling;
            PhaseStartedAt = Now;
            bFinishingEntryLeg = bMissionConfigured && PlannedRoute.Num() > 0;
            if (!bFinishingEntryLeg) PlannedRoute.Reset();
        }
    }
    if (FlightPhase == EAirPatrolPhase::Patrolling)
    {
        if (Now - PhaseStartedAt >= PatrolDuration && Now >= ContinueAttackUntil) { RequestReturn(); return; }
        if (bFinishingEntryLeg)
        {
            if (Now - PhaseStartedAt < 4.0 && FVector::DistSquared(Flight.PositionCm, PlannedRoute[0]) > FMath::Square(25000.0))
                return;
            bFinishingEntryLeg = false;
            PlannedRoute.Reset();
        }
        if (Now < TacticalCommandExpires) return;
        if (PlannedRoute.Num() > 0 && FVector::Dist(Flight.PositionCm, PlannedRoute[0]) <= Radius)
            PlannedRoute.RemoveAt(0);
        while (PlannedRoute.Num() < 3)
        {
            FVector Next;
            if (!ChoosePatrolPoint(Next))
            {
                if (PlannedRoute.Num() > 0) break;
                UE_LOG(LogTemp, Warning, TEXT("%s: no flyable patrol leg inside the zone at %s; returning."),
                    *GetName(), *Flight.PositionCm.ToCompactString());
                RequestReturn();
                return;
            }
            PlannedRoute.Add(Next);
        }
    }
    if (FlightPhase == EAirPatrolPhase::Returning)
    {
        const bool bReachedExit = PlannedRoute.Num() > 0 && FVector::Dist(Flight.PositionCm, PlannedRoute[0]) <= Radius
            && (!bMissionConfigured || PatrolClearance(DespawnPosition) >= 0.0 || PatrolClearance(Flight.PositionCm) < 0.0);
        if (bReachedExit
            || Now - PhaseStartedAt > FMath::Max(ReturnTimeoutSeconds, 10.0)) CompleteMission();
    }
}

void AAutonomousAircraft::RefreshTerrainClearance()
{
    SafeAltitudeCm = -100000000.0;
    for (int32 I = 0; I <= 2; ++I)
    {
        const FVector Probe = Flight.PositionCm + Flight.VelocityMps * (100.0 * I * 3.0);
        SafeAltitudeCm = FMath::Max(SafeAltitudeCm, GroundHeightAt(Probe)
            + FMath::Max(MinimumGroundClearanceCm, 1000.0));
    }
}

void AAutonomousAircraft::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!HasAuthority() || FlightPhase == EAirPatrolPhase::Finished || IsActorBeingDestroyed()) return;
    const double Now = GetWorld()->GetTimeSeconds();
    UpdateMission(Now);
    const bool bUseTacticalWaypoint = FlightPhase == EAirPatrolPhase::Patrolling
        && Now < TacticalCommandExpires;
    if (IsActorBeingDestroyed() || (!bUseTacticalWaypoint && PlannedRoute.IsEmpty())) return;
    const FVector RouteGoal = bUseTacticalWaypoint ? TacticalWaypoint : PlannedRoute[0];
    if (Now >= NextTerrainCheck)
    {
        NextTerrainCheck = Now + 0.25;
        RefreshTerrainClearance();
    }
    const double Gravity = GetWorld()->GetGravityZ() * 0.01;
    if (bMissionConfigured && FlightPhase == EAirPatrolPhase::Patrolling)
        UpdateBoundaryGuidance(RouteGoal, Now, Gravity);
    const FVector FlightGoal = bAvoidingBoundary ? BoundaryWaypoint : RouteGoal;
    constexpr double Step = 1.0 / 120.0;
    Accumulator = FMath::Min(Accumulator + FMath::Max(static_cast<double>(DeltaSeconds), 0.0), 0.25);
    while (Accumulator + 1.e-9 >= Step)
    {
        Accumulator -= Step;
        const FAircraftFlightState PreviousFlight = Flight;
        if (!FAircraftFlightModel::Step(Flight, ActiveFlightSettings(), FlightGoal, SafeAltitudeCm, Gravity, Step)) {
            UE_LOG(LogTemp, Warning, TEXT("%s: flight model rejected the current state at %s."),
                *GetName(), *PreviousFlight.PositionCm.ToCompactString());
            CompleteMission(); return;
        }
        if (bMissionConfigured && FlightPhase == EAirPatrolPhase::Patrolling && PatrolClearance(Flight.PositionCm) < 0.0)
        {
            Flight = PreviousFlight;
            UE_LOG(LogTemp, Warning, TEXT("%s: cannot stay inside the patrol zone; returning early. Local position: %s; half extent: %s; speed: %.1f m/s."),
                *GetName(), *PatrolTransform.InverseTransformPosition(Flight.PositionCm).ToCompactString(),
                *PatrolHalfExtent.ToCompactString(), Flight.VelocityMps.Size());
            RequestReturn();
            return;
        }
        FHitResult Hit;
        SetActorLocationAndRotation(Flight.PositionCm, Flight.Orientation, true, &Hit, ETeleportType::None);
        Flight.PositionCm = GetActorLocation();
        if (Hit.bBlockingHit)
        {
            UE_LOG(LogTemp, Warning, TEXT("%s: aircraft hit %s at %s (phase: %s)."),
                *GetName(), *GetNameSafe(Hit.GetActor()), *Hit.ImpactPoint.ToCompactString(),
                *UEnum::GetValueAsString(FlightPhase));
            CompleteMission();
            return;
        }
    }
    AirspeedKmh = Flight.VelocityMps.Size() * 3.6;
    AngleOfAttackDegrees = Flight.AlphaDegrees;
    LoadFactor = Flight.LoadFactor;
    bStalled = Flight.bStalled;
    if (bShowFlightRoute)
    {
        FVector Previous = GetActorLocation();
        const FColor Color = FlightPhase == EAirPatrolPhase::Returning ? FColor::Orange : FColor::Cyan;
        if (bUseTacticalWaypoint || bAvoidingBoundary)
        {
            const FColor GoalColor = bAvoidingBoundary ? FColor::Yellow : FColor::Red;
            DrawDebugLine(GetWorld(), Previous, FlightGoal, GoalColor, false, 0.0f, 0, 10.0f);
            DrawDebugSphere(GetWorld(), FlightGoal, 1000.0f, 8, GoalColor, false, 0.0f);
            return;
        }
        for (const FVector& Point : PlannedRoute)
        {
            DrawDebugLine(GetWorld(), Previous, Point, Color, false, 0.0f, 0, 10.0f);
            DrawDebugSphere(GetWorld(), Point, 1000.0f, 8, Color, false, 0.0f);
            Previous = Point;
        }
    }
}

void AAutonomousAircraft::CompleteMission()
{
    FlightPhase = EAirPatrolPhase::Finished;
    PlannedRoute.Reset();
    Destroy();
}

void AAutonomousAircraft::EndPlay(const EEndPlayReason::Type Reason)
{
    PlannedRoute.Reset();
    Super::EndPlay(Reason);
}

bool AAutonomousAircraft::CanAcceptCombatOrders() const
{
    return HasAuthority() && GetWorld() && !IsActorBeingDestroyed()
        && FlightPhase == EAirPatrolPhase::Patrolling && !bFinishingEntryLeg && AttackMissileClass && MissilesRemaining > 0;
}

double AAutonomousAircraft::GetAttackMinRangeMeters() const
{
    return bUsesTightPatrolLimits ? FMath::Min(MinLaunchRangeMeters, 350.0) : MinLaunchRangeMeters;
}

bool AAutonomousAircraft::CanAttackTarget(const AActor* Target) const
{
    return IsValid(Target) && !Target->IsActorBeingDestroyed() && Target != this
        && Target->GetWorld() == GetWorld() && Target->GetRootComponent() && !AttackTargetTag.IsNone()
        && Target->ActorHasTag(AttackTargetTag)
        && FVector::DistSquared(GetActorLocation(), Target->GetActorLocation())
        <= FMath::Square(FMath::Max(TargetSearchRangeMeters, 1.0) * 100.0);
}

AActor* AAutonomousAircraft::FindAttackTarget() const
{
    if (!CanAcceptCombatOrders() || AttackTargetTag.IsNone()) return nullptr;
    TArray<AActor*> Candidates;
    UGameplayStatics::GetAllActorsWithTag(this, AttackTargetTag, Candidates);
    AActor* Nearest = nullptr;
    double BestDistanceSquared = TNumericLimits<double>::Max();
    for (AActor* Candidate : Candidates)
    {
        if (!CanAttackTarget(Candidate)) continue;
        const double DistanceSquared = FVector::DistSquared(GetActorLocation(), Candidate->GetActorLocation());
        if (DistanceSquared < BestDistanceSquared)
        {
            Nearest = Candidate;
            BestDistanceSquared = DistanceSquared;
        }
    }
    return Nearest;
}

bool AAutonomousAircraft::ShouldExtendAttackRun(AActor* Target) const
{
    return CanAcceptCombatOrders() && (GetWorld()->GetTimeSeconds() < NextAttackTime
        || (CanAttackTarget(Target) && FVector::Dist(GetActorLocation(), Target->GetActorLocation())
            < GetAttackMinRangeMeters() * 100.0));
}

FVector AAutonomousAircraft::GetMissileLaunchPosition() const
{
    if (IsValid(MissileLaunchPoint)) return MissileLaunchPoint->GetComponentLocation();
    const double NoseOffset = FlightBody->GetScaledBoxExtent().X + 100.0;
    return GetActorLocation() + GetActorForwardVector() * NoseOffset;
}

bool AAutonomousAircraft::CanLaunchAttackMissile(AActor* Target) const
{
    if (!CanAcceptCombatOrders() || !CanAttackTarget(Target) || ShouldExtendAttackRun(Target) || bStalled) return false;
    const double GroundZ = GroundHeightAt(GetActorLocation());
    if (GroundZ <= -100000000.0) return false;
    const double AltitudeMeters = (GetActorLocation().Z - GroundZ) * 0.01;
    double MinAltitude = MinLaunchAltitudeMeters;
    if (bUsesTightPatrolLimits)
    {
        const double CeilingZ = PatrolTransform.TransformPosition(FVector(0, 0, PatrolHalfExtent.Z * 0.85)).Z;
        const double TightMinAltitude = SortieProfile == EAircraftSortieProfile::Typhoon
            ? FMath::Max(170.0, (CeilingZ - GroundZ) * 0.007) : 170.0;
        MinAltitude = FMath::Min(MinAltitude, TightMinAltitude);
    }
    if (AltitudeMeters < MinAltitude || AltitudeMeters > MaxLaunchAltitudeMeters) return false;
    const FVector LaunchPosition = GetMissileLaunchPosition();
    const FVector ToTarget = Target->GetActorLocation() - LaunchPosition;
    const double DistanceMeters = ToTarget.Size() * 0.01;
    if (DistanceMeters < GetAttackMinRangeMeters() || DistanceMeters > MaxLaunchRangeMeters) return false;
    const double ConeCosine = FMath::Cos(FMath::DegreesToRadians(FMath::Clamp(LaunchConeHalfAngleDegrees, 1.0, 89.0)));
    if (FVector::DotProduct(GetActorForwardVector(), ToTarget.GetSafeNormal()) < ConeCosine) return false;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(AircraftLaunchSight), false, this);
    Query.AddIgnoredActor(Target);
    return !GetWorld()->LineTraceTestByChannel(LaunchPosition, Target->GetActorLocation(), ECC_Visibility, Query);
}

bool AAutonomousAircraft::TryLaunchAttackMissile(AActor* Target)
{
    if (!CanLaunchAttackMissile(Target)) return false;
    const FVector LaunchPosition = GetMissileLaunchPosition();
    const FTransform SpawnTransform((Target->GetActorLocation() - LaunchPosition).Rotation(), LaunchPosition);
    auto* Missile = GetWorld()->SpawnActorDeferred<AEnemyAircraftMissile>(AttackMissileClass,
        SpawnTransform, this, this, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
    if (!IsValid(Missile)) return false;
    FlightBody->IgnoreActorWhenMoving(Missile, true);
    Missile->ConfigureLaunch(Target);
    --MissilesRemaining;
    const double Now = GetWorld()->GetTimeSeconds();
    NextAttackTime = Now + FMath::Max(AttackCooldownSeconds, 1.0);
    if (SortieProfile != EAircraftSortieProfile::Custom && MissilesRemaining > 0)
    {
        ContinueAttackUntil = NextAttackTime + 40.0;
        const double RemainingMissionTime = ContinueAttackUntil - Now + FMath::Max(ReturnTimeoutSeconds, 10.0) + 5.0;
        SetLifeSpan(static_cast<float>(FMath::Max(static_cast<double>(GetLifeSpan()), RemainingMissionTime)));
    }
    LastLaunchTarget = Target->GetActorLocation();
    EgressWaypoint.Reset();
    NextEgressPlanTime = 0.0;
    ApproachHeightVariationMeters = ManeuverRandom.FRandRange(-25.0, 25.0);
    UGameplayStatics::FinishSpawningActor(Missile, SpawnTransform);
    if (MissilesRemaining == 0) RequestReturn();
    return true;
}

bool AAutonomousAircraft::SetCombatWaypoint(FVector Waypoint)
{
    if (Waypoint.ContainsNaN()) return false;
    if (bMissionConfigured) Waypoint = ClampToPatrolZone(Waypoint, 0.85);
    if (!PrepareAirLeg(GetActorLocation(), Waypoint) || (bMissionConfigured && PatrolClearance(Waypoint) < 0.0)) return false;
    if (bUsesTightPatrolLimits && PredictPatrolClearance(Waypoint, 4.0, GetWorld()->GetGravityZ() * 0.01) < 0.0)
        return false;
    TacticalWaypoint = Waypoint;
    TacticalCommandExpires = GetWorld()->GetTimeSeconds() + 1.25;
    return true;
}

bool AAutonomousAircraft::FlyAttackApproach(AActor* Target, double AttackAltitudeMeters)
{
    if (!CanAcceptCombatOrders() || !CanAttackTarget(Target) || ShouldExtendAttackRun(Target)) return false;
    EgressWaypoint.Reset();
    const FVector TargetPosition = Target->GetActorLocation();
    const FVector ApproachDirection = (TargetPosition - GetActorLocation()).GetSafeNormal2D();
    if (ApproachDirection.IsNearlyZero()) return false;
    FVector Waypoint = TargetPosition + ApproachDirection * (bUsesTightPatrolLimits ? 30000.0 : 100000.0);
    const double TargetGroundZ = GroundHeightAt(TargetPosition);
    switch (SortieProfile)
    {
    case EAircraftSortieProfile::Typhoon: AttackAltitudeMeters = 620.0; break;
    case EAircraftSortieProfile::F18: AttackAltitudeMeters = 135.0; break;
    case EAircraftSortieProfile::Drone: AttackAltitudeMeters = 240.0; break;
    case EAircraftSortieProfile::Custom: break;
    }
    if (SortieProfile != EAircraftSortieProfile::Custom) AttackAltitudeMeters += ApproachHeightVariationMeters;
    Waypoint.Z = FMath::Max(TargetGroundZ, TargetPosition.Z) + FMath::Max(AttackAltitudeMeters, 1.0) * 100.0;
    return SetCombatWaypoint(Waypoint);
}

bool AAutonomousAircraft::FlyAttackEgress()
{
    if (!CanAcceptCombatOrders()) return false;
    if (SortieProfile != EAircraftSortieProfile::Custom && GetWorld()->GetTimeSeconds() < NextAttackTime)
    {
        if (EgressWaypoint.IsSet()
            && FVector::Dist2D(Flight.PositionCm, EgressWaypoint.GetValue()) > Flight.VelocityMps.Size() * 150.0
            && SetCombatWaypoint(EgressWaypoint.GetValue())) return true;
        if (PlanAttackEgress()) return true;
        ResumePatrol();
        return true;
    }
    if (bUsesTightPatrolLimits)
    {
        ResumePatrol();
        return true;
    }
    FVector Waypoint = GetActorLocation() + GetActorForwardVector().GetSafeNormal2D() * 150000.0;
    return SetCombatWaypoint(Waypoint);
}

bool AAutonomousAircraft::PlanAttackEgress()
{
    const double Now = GetWorld()->GetTimeSeconds();
    if (Now < NextEgressPlanTime) return false;
    NextEgressPlanTime = Now + 1.0;
    EgressWaypoint.Reset();

    FVector EgressReference = LastLaunchTarget;
    if (SortieProfile == EAircraftSortieProfile::Typhoon)
    {
        static const FName IncomingMissileTag(TEXT("PlayerAirMissile"));
        TArray<AActor*> IncomingMissiles;
        UGameplayStatics::GetAllActorsWithTag(this, IncomingMissileTag, IncomingMissiles);
        double NearestDistSq = FMath::Square(500000.0);
        for (const AActor* Missile : IncomingMissiles)
        {
            if (!IsValid(Missile) || Missile->IsActorBeingDestroyed()) continue;
            const FVector ToAircraft = Flight.PositionCm - Missile->GetActorLocation();
            const double DistSq = ToAircraft.SizeSquared();
            if (DistSq >= NearestDistSq || FVector::DotProduct(Missile->GetVelocity(), ToAircraft) <= 0.0) continue;
            NearestDistSq = DistSq;
            EgressReference = Missile->GetActorLocation();
        }
    }
    const FVector Away = (Flight.PositionCm - EgressReference).GetSafeNormal2D();
    const FVector Heading = Flight.VelocityMps.GetSafeNormal2D();
    const double TurnAngle = SortieProfile == EAircraftSortieProfile::Typhoon ? 90.0
        : SortieProfile == EAircraftSortieProfile::F18 ? 60.0 : 30.0;
    const double Distance = Flight.VelocityMps.Size() * ManeuverRandom.FRandRange(450.0, 700.0);
    const double TurnVariation = ManeuverRandom.FRandRange(-12.0, 12.0);
    const FVector Left = Away.RotateAngleAxis(-(TurnAngle + TurnVariation), FVector::UpVector);
    const FVector Right = Away.RotateAngleAxis(TurnAngle + TurnVariation, FVector::UpVector);
    const bool bTryLeftFirst = FVector::DotProduct(Heading, Left) >= FVector::DotProduct(Heading, Right);
    const FVector Directions[] = { bTryLeftFirst ? Left : Right, bTryLeftFirst ? Right : Left };

    for (const FVector& Direction : Directions)
    {
        FVector Waypoint = Flight.PositionCm + Direction * Distance;
        const double Ground = GroundHeightAt(Waypoint);
        const double Clearance = MinimumGroundClearanceCm + 1500.0;
        Waypoint.Z = Ground > -100000000.0 ? Ground + Clearance : Flight.PositionCm.Z;
        if (bMissionConfigured) Waypoint = ClampToPatrolZone(Waypoint, 0.8);
        if (FVector::Dist2D(Flight.PositionCm, Waypoint) < Flight.VelocityMps.Size() * 250.0) continue;
        if (SetCombatWaypoint(Waypoint))
        {
            EgressWaypoint = TacticalWaypoint;
            return true;
        }
    }
    return false;
}

void AAutonomousAircraft::ResumePatrol()
{
    if (HasAuthority()) TacticalCommandExpires = 0.0;
}
