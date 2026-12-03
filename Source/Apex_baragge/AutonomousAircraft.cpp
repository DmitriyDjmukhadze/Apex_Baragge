#include "AutonomousAircraft.h"
#include "CombatTargetLibrary.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "EnemyAircraftMissile.h"
#include "Kismet/GameplayStatics.h"
#include "Components/ArrowComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"
#include "UObject/Class.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"


namespace
{
    constexpr double AttackHorizontalAngleDegrees = 30.0;
    constexpr double AttackBoundaryLookAheadSeconds = 1.0;

    // Check whether the aircraft crosses the exit volume.
    bool SweptFlightBodyTouchesExit(const FVector& Start, const UBoxComponent& Body,
        const FTransform& ExitTransform, const FBox& ExitBounds)
    {
        const FVector End = Body.GetComponentLocation();
        const FVector ExitCenter = ExitTransform.TransformPosition(ExitBounds.GetCenter());
        const FVector ExitExtent = ExitBounds.GetExtent() * ExitTransform.GetScale3D().GetAbs();
        const FVector BodyExtent = Body.GetScaledBoxExtent();
        const FQuat BodyRotation = Body.GetComponentQuat();
        const FQuat ExitRotation = ExitTransform.GetRotation();
        const FVector BodyAxes[] = { BodyRotation.GetAxisX(), BodyRotation.GetAxisY(), BodyRotation.GetAxisZ() };
        const FVector ExitAxes[] = { ExitRotation.GetAxisX(), ExitRotation.GetAxisY(), ExitRotation.GetAxisZ() };
        const FVector Offset = Start - ExitCenter;
        const FVector Movement = End - Start;

        // Intersect the times at which the two boxes overlap on every separating axis.
        // Hold the body's new orientation fixed over this flight substep.
        double Entry = 0.0;
        double Leave = 1.0;
        const auto OverlapsAlong = [&](const FVector& Axis)
            {
                if (Axis.IsNearlyZero()) return true;

                double Radius = 0.0;
                for (int32 Index = 0; Index < 3; ++Index)
                {
                    Radius += BodyExtent[Index] * FMath::Abs(FVector::DotProduct(BodyAxes[Index], Axis))
                        + ExitExtent[Index] * FMath::Abs(FVector::DotProduct(ExitAxes[Index], Axis));
                }

                const double Separation = FVector::DotProduct(Offset, Axis);
                const double Travel = FVector::DotProduct(Movement, Axis);
                if (FMath::IsNearlyZero(Travel, 1.e-8))
                    return FMath::Abs(Separation) <= Radius;

                const double Near = (-Radius - Separation) / Travel;
                const double Far = (Radius - Separation) / Travel;
                Entry = FMath::Max(Entry, FMath::Min(Near, Far));
                Leave = FMath::Min(Leave, FMath::Max(Near, Far));
                return Entry <= Leave;
            };

        for (const FVector& Axis : BodyAxes)
            if (!OverlapsAlong(Axis)) return false;

        for (const FVector& Axis : ExitAxes)
            if (!OverlapsAlong(Axis)) return false;

        for (const FVector& BodyAxis : BodyAxes)
            for (const FVector& ExitAxis : ExitAxes)
                if (!OverlapsAlong(FVector::CrossProduct(BodyAxis, ExitAxis))) return false;
        return true;
    }


}

// Create the components and set the initial defaults.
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


// Set the patrol area, return route and mission timing.
// Local bounds are retained so rotated and scaled level volumes remain usable.
void AAutonomousAircraft::ConfigureMission(const FTransform& Area, const FVector& Extent,
    const FVector& ReturnPoint, double Seconds, int32 Seed, const UBoxComponent* ExitBox,
    const TArray<FVector>& ApproachPoints, const UBoxComponent* F18ReentryBox)
{
    if (HasActorBegunPlay()) return;

    PatrolTransform = Area;
    PatrolHalfExtent = Extent.GetAbs().ComponentMax(FVector(1.0));
    DespawnPosition = ReturnPoint;
    ExitLocalBounds = FBox(ForceInit);
    if (IsValid(ExitBox))
    {
        ExitVolumeTransform = ExitBox->GetComponentTransform();
        const FVector ExtentCm = ExitBox->GetUnscaledBoxExtent();
        ExitLocalBounds = FBox(-ExtentCm, ExtentCm);
        DespawnPosition = ExitVolumeTransform.GetLocation();
        ExitApproachPoints = ApproachPoints;
    }
    PatrolDuration = FMath::IsFinite(Seconds) ? FMath::Max(Seconds, 1.0) : 120.0;
    F18ReentryBounds = FBox(ForceInit);
    if (IsValid(F18ReentryBox))
    {
        F18ReentryTransform = F18ReentryBox->GetComponentTransform();
        const FVector HalfExtent = F18ReentryBox->GetUnscaledBoxExtent();
        F18ReentryBounds = FBox(-HalfExtent, HalfExtent);
    }
    RouteRandom.Initialize(Seed);
    ManeuverRandom.Initialize(Seed ^ 0x51A17);
    bMissionConfigured = true;
}


// Set up the component or actor when play begins.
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

    // Prepare the flight settings and initial state.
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


// Expose the solver velocity in Unreal centimeters per second.
FVector AAutonomousAircraft::GetVelocity() const
{
    return HasAuthority() ? Flight.VelocityMps * 100.0 : Super::GetVelocity();
}


// Apply the selected aircraft profile.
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


// Find a reachable entry point inside the patrol area.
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


// Restrict a world position to a fraction of the oriented patrol box.
FVector AAutonomousAircraft::ClampToPatrolZone(const FVector& Point, double ExtentFraction) const
{
    FVector Local = PatrolTransform.InverseTransformPosition(Point);
    const FVector Limit = PatrolHalfExtent * ExtentFraction;
    Local = Local.BoundToBox(-Limit, Limit);
    return PatrolTransform.TransformPosition(Local);
}


// Measure the smallest signed distance to the patrol box faces.
double AAutonomousAircraft::PatrolClearance(const FVector& Point) const
{
    const FVector Local = PatrolTransform.InverseTransformPosition(Point).GetAbs();
    const FVector Clearance = (PatrolHalfExtent - Local) * PatrolTransform.GetScale3D().GetAbs();
    return Clearance.GetMin();
}


// Select flight settings for patrol, combat, or the return approach.
// Patrol, attack alignment and exit guidance can use different tuning.
FAircraftFlightSettings AAutonomousAircraft::GetFlightSettings(bool bEgress, bool bAligning) const
{
    const bool bReturning = FlightPhase == EAirPatrolPhase::Returning;
    FAircraftFlightSettings Settings = bReturning ? FlightSettings : PatrolFlightSettings;
    if (bReturning && ExitLocalBounds.IsValid)
    {
        Settings.CruiseSpeedMps = ReturnTargetSpeed;
        Settings.TurnSpeedMps = 0.0;
        Settings.bUseApproachSpeedBrake = true;
        Settings.bTrackExitGlideSlope = true;
        Settings.bAssistExitAltitude = SortieProfile == EAircraftSortieProfile::Typhoon
            || SortieProfile == EAircraftSortieProfile::F18
            || SortieProfile == EAircraftSortieProfile::Drone;
        if (SortieProfile == EAircraftSortieProfile::Drone)
            Settings.CourseTurnRateDegrees = 9.0;
        Settings.MaxClimbSpeedMps = FMath::Max(Settings.MaxClimbSpeedMps, 18.0);
    }
    // Keep drone combat turns controllable without changing normal patrol tuning.
    if (SortieProfile == EAircraftSortieProfile::Drone && (bEgress || bAligning))
        Settings.CourseTurnRateDegrees = 9.0;

    const bool bJet = SortieProfile == EAircraftSortieProfile::Typhoon || SortieProfile == EAircraftSortieProfile::F18;
    if (bJet) Settings.CourseTurnRateDegrees = FMath::Clamp(JetCourseTurnRateDegrees, 0.0, 30.0);
    if (bEgress && bJet && !bRepositioningForAttack)
    {
        Settings.MaxBankDegrees = EgressMaxBankDegrees;
        Settings.MaxRollRateDegrees = EgressMaxRollRateDegrees;
        Settings.MaxPitchDegrees = EgressMaxPitchDegrees;
        Settings.MaxPitchRateDegrees = EgressMaxPitchRateDegrees;
        Settings.GuidanceLookAheadSeconds = EgressLookAheadSeconds;
        Settings.bUseEgressAltitudeControl = SortieProfile == EAircraftSortieProfile::F18;
    }
    if (bJet && (bAligning || (bEgress && bRepositioningForAttack)))
    {
        Settings.HorizontalGuidanceGain = FMath::Clamp(AttackAlignmentTurnGain, 1.0, 3.0);
        Settings.MaxBankDegrees = FMath::Min(78.0,
            Settings.MaxBankDegrees + (Settings.HorizontalGuidanceGain - 1.0) * 12.0);
    }
    return Settings;
}


// Simulate a candidate leg and measure its predicted patrol clearance.
double AAutonomousAircraft::PredictPatrolClearance(const FVector& Goal, double Horizon, double Gravity,
    const FAircraftFlightSettings& Settings, FAircraftFlightState* InOutPrediction) const
{
    FAircraftFlightState Prediction = InOutPrediction ? *InOutPrediction : Flight;
    double MinClearance = TNumericLimits<double>::Max();
    constexpr double PredictionStep = 1.0 / 60.0;
    for (double Time = PredictionStep; Time <= Horizon; Time += PredictionStep)
    {
        if (!FAircraftFlightModel::Step(Prediction, Settings, Goal, SafeAltitudeCm, Gravity, PredictionStep))
            return -TNumericLimits<double>::Max();
        const double Clearance = PatrolClearance(Prediction.PositionCm);
        if (Clearance < 0.0) return (Time - Horizon) * 100000.0 + Clearance;

        MinClearance = FMath::Min(MinClearance, Clearance);
    }
    if (InOutPrediction) *InOutPrediction = Prediction;
    return MinClearance;
}


// Choose recovery guidance before the aircraft leaves patrol bounds.
// Predicted motion is used to select an inward recovery turn.
void AAutonomousAircraft::UpdateBoundaryGuidance(const FVector& Goal, double Now, double Gravity,
    const FAircraftFlightSettings& Settings, bool bHasAttackLeg)
{
    if (Now < NextBoundaryCheck) return;

    NextBoundaryCheck = Now + 0.5;
    const double Bank = FMath::DegreesToRadians(FMath::Clamp(Settings.MaxBankDegrees, 5.0, 70.0));
    const double TurnTime = Flight.VelocityMps.Size() / FMath::Max(FMath::Abs(Gravity) * FMath::Tan(Bank), 0.1);
    const double Horizon = FMath::Clamp(TurnTime * 1.5 + 3.0, 8.0, 28.0);
    const double ClearanceBuffer = FMath::Min(PatrolClearance(Flight.PositionCm) * 0.8,
        Flight.VelocityMps.Size() * 100.0);
    double BestClearance = PredictPatrolClearance(Goal, Horizon, Gravity, Settings);
    if (BestClearance >= ClearanceBuffer)
    {
        bAvoidingBoundary = false;
        bHasAttackRecoveryWaypoint = false;
        return;
    }

    // The attack waypoint is temporary. Test a short continuation followed by a turn back inside.
    FAircraftFlightState AttackEnd = Flight;
    const bool bCanContinueAttack = bHasAttackLeg && PredictPatrolClearance(Goal, AttackBoundaryLookAheadSeconds,
        Gravity, Settings, &AttackEnd) >= ClearanceBuffer;
    const auto TryReserveRecovery = [&](FVector Candidate)
        {
            if (!bCanContinueAttack || !PrepareAirLeg(AttackEnd.PositionCm, Candidate)
                || PatrolClearance(Candidate) < 0.0) return false;

            FAircraftFlightState Recovery = AttackEnd;
            if (PredictPatrolClearance(Candidate, Horizon, Gravity, Settings, &Recovery) < ClearanceBuffer)
                return false;
            BoundaryWaypoint = Candidate;
            bHasAttackRecoveryWaypoint = true;
            bAvoidingBoundary = false;
            return true;
        };
    const auto GetRecoveryCandidate = [this](int32 Index)
        {
            const double Angle = Index * (PI / 4.0);
            const FVector Offset = Index == 8 ? FVector::ZeroVector
                : FVector(FMath::Cos(Angle) * PatrolHalfExtent.X, FMath::Sin(Angle) * PatrolHalfExtent.Y, 0.0) * 0.6;
            return PatrolTransform.TransformPosition(Offset);
        };

    const bool bHasPreviousRecovery = bAvoidingBoundary || bHasAttackRecoveryWaypoint;
    if (bHasPreviousRecovery && TryReserveRecovery(BoundaryWaypoint)) return;

    for (int32 Index = 0; bCanContinueAttack && Index < 9; ++Index)
    {
        const FVector Candidate = GetRecoveryCandidate(Index);
        if (FVector::DistSquared2D(AttackEnd.PositionCm, Candidate) >= FMath::Square(20000.0)
            && TryReserveRecovery(Candidate)) return;
    }

    bHasAttackRecoveryWaypoint = false;
    if (bHasPreviousRecovery)
    {
        const double Clearance = PredictPatrolClearance(BoundaryWaypoint, Horizon, Gravity, Settings);
        bAvoidingBoundary = Clearance > BestClearance;
        if (Clearance >= ClearanceBuffer) return;

        if (bAvoidingBoundary) BestClearance = Clearance;
    }
    for (int32 Index = 0; Index < 9; ++Index)
    {
        FVector Candidate = GetRecoveryCandidate(Index);
        if (FVector::DistSquared2D(Flight.PositionCm, Candidate) < FMath::Square(20000.0)
            || !PrepareAirLeg(Flight.PositionCm, Candidate) || PatrolClearance(Candidate) < 0.0) continue;
        const double Clearance = PredictPatrolClearance(Candidate, Horizon, Gravity, Settings);
        if (Clearance > BestClearance)
        {
            BestClearance = Clearance;
            BoundaryWaypoint = Candidate;
            bAvoidingBoundary = true;
        }
    }
}


// Trace world-static geometry to find the ground height at a location.
// Only world-static geometry is traced; a sentinel value indicates a missed trace.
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


// Validate terrain clearance, climb angle, and obstacles along a flight leg.
// Steep climbs and intersections with static geometry are rejected.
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


// Sample and score reachable patrol waypoints.
bool AAutonomousAircraft::ChoosePatrolPoint(FVector& OutPoint)
{
    const FVector From = PlannedRoute.IsEmpty() ? Flight.PositionCm : PlannedRoute.Last();
    const FVector Heading = PlannedRoute.Num() >= 2
        ? (PlannedRoute.Last() - PlannedRoute[PlannedRoute.Num() - 2]).GetSafeNormal2D()
        : Flight.Orientation.GetAxisX().GetSafeNormal2D();
    const FVector Extent = PatrolHalfExtent * PatrolTransform.GetScale3D().GetAbs();
    const double MinLeg = FMath::Min(FMath::Max(50000.0, PatrolFlightSettings.CruiseSpeedMps * 100.0 * 10.0),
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


// Stop tactical guidance and start the mission return route.
void AAutonomousAircraft::RequestReturn()
{
    if (!HasAuthority() || FlightPhase == EAirPatrolPhase::Returning || FlightPhase == EAirPatrolPhase::Finished) return;

    ResumePatrol();
    bFinishingEntryLeg = false;
    bAvoidingBoundary = false;
    bHasAttackRecoveryWaypoint = false;
    FlightPhase = EAirPatrolPhase::Returning;
    PhaseStartedAt = GetWorld()->GetTimeSeconds();
    PlannedRoute.Reset();
    if (ExitLocalBounds.IsValid)
    {
        NextTerrainCheck = 0.0;
        PlanExitRoute();
        return;
    }

    FVector Goal = DespawnPosition;
    if (!PrepareAirLeg(Flight.PositionCm, Goal))
    {
        // Keep a flyable exit direction; timeout guarantees eventual cleanup if blocked.
        Goal = DespawnPosition;
        Goal.Z = FMath::Max(Goal.Z, Flight.PositionCm.Z);
    }
    PlannedRoute.Add(Goal);
}


// Advance entry, patrol, and return mission phases.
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

        if (PlannedRoute.Num() > 0 && FVector::Dist2D(Flight.PositionCm, PlannedRoute[0]) <= Radius)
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
        constexpr double ExitAcceptanceRadiusCm = 7500.0;
        const bool bReachedExit = !ExitLocalBounds.IsValid && PlannedRoute.Num() > 0
            && FVector::DistSquared(Flight.PositionCm, PlannedRoute[0]) <= FMath::Square(ExitAcceptanceRadiusCm);
        if (bReachedExit)
        {
            CompleteMission();
        }
        else if (Now - PhaseStartedAt > FMath::Max(ReturnTimeoutSeconds, 10.0))
        {
            if (ExitLocalBounds.IsValid)
            {
                const FVector LocalPosition = ExitVolumeTransform.InverseTransformPosition(Flight.PositionCm);
                UE_LOG(LogTemp, Warning, TEXT("%s: return timed out before reaching the exit volume. Gate-local position=%s, bounds=%s, terrain floor Z=%.0f cm."),
                    *GetName(), *LocalPosition.ToCompactString(), *ExitLocalBounds.ToString(), SafeAltitudeCm);
            }
            else
            {
                UE_LOG(LogTemp, Warning, TEXT("%s: return timed out before reaching the exit."), *GetName());
            }
            CompleteMission();
        }
    }
}


namespace
{
    constexpr double ReturnBrakeMps2 = 4.0;

    // Compute the horizontal right direction used to construct return turn circles.
    FVector ReturnRight(const FVector& Heading)
    {
        return FVector::CrossProduct(FVector::UpVector, Heading);
    }


    // Compute the directed arc angle between two return-route bearings.
    double ReturnArcDegrees(const FVector& From, const FVector& To, double Side)
    {
        const double Angle = FMath::RadiansToDegrees(FMath::Atan2(
            FVector::CrossProduct(From, To).Z, FVector::DotProduct(From, To)));
        return FMath::Abs(Angle) < 1.e-5 ? 0.0 : FMath::Fmod(360.0 + Side * Angle, 360.0);
    }


}

// Build a turn and final approach through the configured exit markers.
// Turning arcs are tested before joining the final exit approach.
void AAutonomousAircraft::PlanExitRoute()
{
    const FVector Start = Flight.PositionCm;
    const FVector Exit = ExitVolumeTransform.TransformPosition(ExitLocalBounds.GetCenter());
    FVector Heading = Flight.VelocityMps.GetSafeNormal2D();
    if (Heading.IsNearlyZero()) Heading = Flight.Orientation.GetAxisX().GetSafeNormal2D();
    if (Heading.IsNearlyZero()) Heading = FVector::ForwardVector;

    const FVector Marker = ExitApproachPoints.IsEmpty() ? Start : ExitApproachPoints.Last();
    FVector FinalHeading = (Exit - Marker).GetSafeNormal2D();
    if (FinalHeading.IsNearlyZero()) FinalHeading = Heading;

    const double Gravity = FMath::Max(FMath::Abs(GetWorld()->GetGravityZ()) * 0.01, 1.0);
    const double Bank = FMath::DegreesToRadians(FMath::Clamp(FlightSettings.MaxBankDegrees - 5.0, 5.0, 55.0));
    const double ReserveAlpha = FMath::DegreesToRadians(FMath::Clamp(FlightSettings.StallAngleDegrees - 5.0, 2.0, 30.0));
    const double LiftCoefficient = FAircraftFlightModel::LiftCoefficient(ReserveAlpha, FlightSettings);
    const double LiftFactor = 0.5 * FlightSettings.AirDensityKgM3 * FlightSettings.WingAreaM2
        * LiftCoefficient * FMath::Cos(Bank);
    const double LiftSpeed = FMath::Sqrt(FMath::Max(FlightSettings.MassKg, 1.0) * Gravity / FMath::Max(LiftFactor, 1.0));
    const double TurnSpeed = FMath::Max3(25.0, FlightSettings.MinimumControlSpeedMps * 1.2, LiftSpeed * 1.2);
    const double StraightSpeed = FMath::Clamp(PatrolFlightSettings.CruiseSpeedMps, TurnSpeed, TurnSpeed * 1.45);
    const double Radius = FMath::Square(TurnSpeed) / (Gravity * FMath::Tan(Bank)) * 100.0;
    const double CurrentSpeed = Flight.VelocityMps.Size2D();
    const double BrakeLead = FMath::Max(0.0, FMath::Square(CurrentSpeed) - FMath::Square(TurnSpeed))
        / (2.0 * ReturnBrakeMps2) * 100.0;
    const double MarkerDistance = FVector::Dist2D(Marker, Exit);
    const double MergeDistance = FMath::Max(MarkerDistance, FMath::Max(Radius * 0.55, TurnSpeed * 400.0));
    FVector Merge = Exit - FinalHeading * MergeDistance;

    // Use the marker's horizontal direction for F18 and Drone.
    // Their return altitude converges on the gate rather than the marker.
    Merge.Z = SortieProfile == EAircraftSortieProfile::Drone || SortieProfile == EAircraftSortieProfile::F18
        ? Exit.Z
        : Marker.Z;

    TArray<FVector> BestRoute;
    TArray<double> BestSpeeds;
    double BestTime = TNumericLimits<double>::Max();

    // Try the current course as well as a braking leg before committing to a tight turn.
    const int32 EntryOptionCount = BrakeLead > 1.0 ? 2 : 1;
    for (int32 Option = 0; Option < EntryOptionCount; ++Option)
    {
        const bool bBrakeFirst = Option == 1;
        const double Lead = bBrakeFirst ? BrakeLead : 0.0;
        const double EntrySpeed = bBrakeFirst ? TurnSpeed : FMath::Max(TurnSpeed, CurrentSpeed);
        const double TurnRadius = Radius * FMath::Square(EntrySpeed / TurnSpeed);
        const FVector TurnStart = Start + Heading * Lead;

        const auto Consider = [&](double FirstSide, double MiddleSide, double LastSide,
            const FVector& FirstCenter, const FVector& MiddleCenter, const FVector& LastCenter,
            const FVector& FirstTangent, const FVector& LastTangent, double StraightLength)
            {
                const double FirstArc = ReturnArcDegrees(Heading, FirstTangent, FirstSide);
                const double MiddleArc = MiddleSide == 0.0 ? 0.0 : ReturnArcDegrees(FirstTangent, LastTangent, MiddleSide);
                const double LastArc = ReturnArcDegrees(LastTangent, FinalHeading, LastSide);
                const double ArcLength = TurnRadius * FMath::DegreesToRadians(FirstArc + MiddleArc + LastArc);
                const double Length = Lead + StraightLength + ArcLength;
                const double Time = (Lead / FMath::Max((CurrentSpeed + TurnSpeed) * 0.5, TurnSpeed)
                    + ArcLength / TurnSpeed + StraightLength / StraightSpeed) * 0.01;
                if (Time >= BestTime) return;

                TArray<FVector> Points{ Start };
                TArray<double> Speeds;
                double Distance = 0.0;
                const auto Add = [&](FVector Point, double Increment, double Speed)
                    {
                        Distance += Increment;
                        Point.Z = FMath::Lerp(Start.Z, Merge.Z, FMath::Clamp(Distance / FMath::Max(Length, 1.0), 0.0, 1.0));
                        if (FVector::DistSquared2D(Points.Last(), Point) <= 1.0) return;

                        Points.Add(Point);
                        Speeds.Add(Speed);
                    };
                const auto AppendArc = [&](const FVector& Center, const FVector& From, double Angle, double Side)
                    {
                        const int32 Samples = FMath::CeilToInt(Angle / 8.0);
                        const FVector Radial = -ReturnRight(From) * (TurnRadius * Side);
                        for (int32 Index = 1; Index <= Samples; ++Index)
                            Add(Center + Radial.RotateAngleAxis(Angle * Index / Samples * Side, FVector::UpVector),
                                TurnRadius * FMath::DegreesToRadians(Angle / Samples), TurnSpeed);
                    };

                if (bBrakeFirst) Add(TurnStart, Lead, TurnSpeed);
                AppendArc(FirstCenter, Heading, FirstArc, FirstSide);
                if (MiddleSide != 0.0)
                    AppendArc(MiddleCenter, FirstTangent, MiddleArc, MiddleSide);
                else if (StraightLength > 1.0)
                    Add(LastCenter - ReturnRight(LastTangent) * (TurnRadius * LastSide), StraightLength, StraightSpeed);
                AppendArc(LastCenter, LastTangent, LastArc, LastSide);

                if (FVector::DistSquared2D(Points.Last(), Merge) > 1.0)
                {
                    Points.Add(Merge);
                    Speeds.Add(TurnSpeed);
                }
                else if (Points.Num() > 1)
                {
                    Points.Last() = Merge;
                }

                // Keep a settled speed on final so the aircraft tracks the exit height.
                Points.Add(Exit);
                Speeds.Add(TurnSpeed);
                BestRoute = MoveTemp(Points);
                BestSpeeds = MoveTemp(Speeds);
                BestTime = Time;
            };

        for (const double FirstSide : {-1.0, 1.0})
        {
            const FVector FirstCenter = TurnStart + ReturnRight(Heading) * (TurnRadius * FirstSide);
            for (const double LastSide : {-1.0, 1.0})
            {
                const FVector LastCenter = Merge + ReturnRight(FinalHeading) * (TurnRadius * LastSide);
                const FVector Delta = LastCenter - FirstCenter;
                const double Separation = Delta.Size2D();
                const double Offset = (LastSide - FirstSide) * TurnRadius;
                if (Separation + 1.e-6 < FMath::Abs(Offset)) continue;
                const double Straight = FMath::Sqrt(FMath::Max(0.0, FMath::Square(Separation) - FMath::Square(Offset)));
                const double Angle = FMath::RadiansToDegrees(FMath::Atan2(-Offset, Straight));
                const FVector Tangent = Separation > 1.e-6
                    ? Delta.GetSafeNormal2D().RotateAngleAxis(Angle, FVector::UpVector) : Heading;
                Consider(FirstSide, 0.0, LastSide, FirstCenter, FVector::ZeroVector, LastCenter, Tangent, Tangent, Straight);

                if (FirstSide != LastSide || Separation <= 1.0 || Separation >= 4.0 * TurnRadius) continue;
                const double CenterOffset = FMath::Sqrt(FMath::Square(2.0 * TurnRadius) - FMath::Square(Separation * 0.5));
                for (const double Side : {-1.0, 1.0})
                {
                    const FVector Middle = (FirstCenter + LastCenter) * 0.5
                        + ReturnRight(Delta.GetSafeNormal2D()) * (Side * CenterOffset);
                    const FVector FirstTangent = ReturnRight((Middle - FirstCenter).GetSafeNormal2D()) * FirstSide;
                    const FVector LastTangent = ReturnRight((Middle - LastCenter).GetSafeNormal2D()) * FirstSide;
                    Consider(FirstSide, -FirstSide, LastSide, FirstCenter, Middle, LastCenter, FirstTangent, LastTangent, 0.0);
                }
            }
        }
    }

    PlannedRoute = MoveTemp(BestRoute);
    ReturnSegmentSpeeds = MoveTemp(BestSpeeds);
    ReturnSegment = 0;
    ReturnTargetSpeed = TurnSpeed;
    ReturnReplanTime = GetWorld()->GetTimeSeconds() + 5.0;
    ReturnProgressSegment = 0;
    ReturnProgressAlong = 0.0;
    if (bShowFlightRoute)
        UE_LOG(LogTemp, Log, TEXT("%s: planned exit with %d points, turn speed %.0f km/h, straight speed %.0f km/h."),
            *GetName(), PlannedRoute.Num(), TurnSpeed * 3.6, StraightSpeed * 3.6);
}


// Advance along the planned exit path and select its target speed.
FVector AAutonomousAircraft::FollowExitRoute()
{
    const FVector Position = Flight.PositionCm;
    const int32 LastSegment = PlannedRoute.Num() - 2;
    double Along = 0.0;
    double Length = 0.0;
    for (;;)
    {
        const FVector& From = PlannedRoute[ReturnSegment];
        const FVector& To = PlannedRoute[ReturnSegment + 1];
        Length = FVector::Dist2D(From, To);
        Along = FVector::DotProduct(Position - From, (To - From).GetSafeNormal2D());
        if (ReturnSegment >= LastSegment || (Length > 1.0 && Along < Length)) break;
        ++ReturnSegment;
    }

    const double LookAhead = FMath::Clamp(Flight.VelocityMps.Size2D() * 160.0, 6500.0, 30000.0);
    const FVector& From = PlannedRoute[ReturnSegment];
    const FVector& To = PlannedRoute[ReturnSegment + 1];
    const FVector Closest = FMath::Lerp(From, To, FMath::Clamp(Along / FMath::Max(Length, 1.0), 0.0, 1.0));
    const double Now = GetWorld()->GetTimeSeconds();
    if (Now >= ReturnReplanTime)
    {
        const bool bProgressing = ReturnSegment > ReturnProgressSegment || Along > ReturnProgressAlong + 500.0;
        const bool bOvershotExit = ReturnSegment == LastSegment && Along > Length + LookAhead;
        const bool bOffCourse = FVector::DistSquared2D(Position, Closest) > FMath::Square(LookAhead * 2.5);
        if (!bProgressing || bOvershotExit || bOffCourse)
        {
            PlanExitRoute();
            Along = 0.0;
            Length = FVector::Dist2D(PlannedRoute[0], PlannedRoute[1]);
        }
        else
        {
            ReturnReplanTime = Now + 5.0;
            ReturnProgressSegment = ReturnSegment;
            ReturnProgressAlong = Along;
        }
    }

    const double Progress = FMath::Clamp(Along, 0.0, Length);
    ReturnTargetSpeed = ReturnSegmentSpeeds[ReturnSegment];
    double DistanceToNextSegment = Length - Progress;
    for (int32 Index = ReturnSegment + 1; Index < ReturnSegmentSpeeds.Num(); ++Index)
    {
        const double BrakingDistanceM = FMath::Max(0.0, DistanceToNextSegment * 0.01 - ReturnTargetSpeed);
        const double EntrySpeed = FMath::Sqrt(FMath::Square(ReturnSegmentSpeeds[Index])
            + 2.0 * ReturnBrakeMps2 * BrakingDistanceM);
        ReturnTargetSpeed = FMath::Min(ReturnTargetSpeed, EntrySpeed);
        DistanceToNextSegment += FVector::Dist2D(PlannedRoute[Index], PlannedRoute[Index + 1]);
    }

    double Distance = (ReturnSegment == PlannedRoute.Num() - 2 ? FMath::Max(0.0, Along) : Progress) + LookAhead;
    for (int32 Index = ReturnSegment; Index + 1 < PlannedRoute.Num(); ++Index)
    {
        const FVector& A = PlannedRoute[Index];
        const FVector& B = PlannedRoute[Index + 1];
        const double SegmentLength = FVector::Dist2D(A, B);
        if (Distance <= SegmentLength && SegmentLength > 1.0)
            return FMath::Lerp(A, B, Distance / SegmentLength);
        Distance -= SegmentLength;
    }
    const FVector& Exit = PlannedRoute.Last();
    return Exit + (Exit - PlannedRoute[PlannedRoute.Num() - 2]).GetSafeNormal2D() * Distance;
}


// Update the terrain altitude floor along the current flight direction.
void AAutonomousAircraft::RefreshTerrainClearance()
{
    SafeAltitudeCm = -100000000.0;
    const double PatrolClearanceCm = FMath::Max(MinimumGroundClearanceCm, 1000.0);
    const bool bReturningToGate = FlightPhase == EAirPatrolPhase::Returning && ExitLocalBounds.IsValid;
    const double ExitClearanceCm = bReturningToGate ? FlightBody->GetScaledBoxExtent().Size() + 500.0 : 0.0;
    if (bReturningToGate && SortieProfile == EAircraftSortieProfile::F18)
    {
        // Beyond the landscape, the terrain probes may miss entirely.
        SafeAltitudeCm = ExitVolumeTransform.TransformPosition(ExitLocalBounds.GetCenter()).Z;
    }
    for (int32 I = 0; I <= 2; ++I)
    {
        const FVector Probe = Flight.PositionCm + Flight.VelocityMps * (100.0 * I * 3.0);
        const double GroundZ = GroundHeightAt(Probe);
        if (GroundZ <= -100000000.0) continue;
        double ClearanceCm = PatrolClearanceCm;
        if (bReturningToGate)
        {
            const double DistanceToGateCm = FVector::Dist2D(Probe, DespawnPosition);
            const double ApproachAlpha = FMath::Clamp((80000.0 - DistanceToGateCm) / 50000.0, 0.0, 1.0);
            ClearanceCm = FMath::Lerp(PatrolClearanceCm, FMath::Min(PatrolClearanceCm, ExitClearanceCm), ApproachAlpha);
        }
        SafeAltitudeCm = FMath::Max(SafeAltitudeCm, GroundZ + ClearanceCm);
    }
}


// Handle projectile contact before the flight solver treats it as a world collision.
void AAutonomousAircraft::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp,
    bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
    Super::NotifyHit(
        MyComp, Other, OtherComp, bSelfMoved,
        HitLocation, HitNormal, NormalImpulse, Hit);
    if (!HasAuthority() || IsActorBeingDestroyed() ||
        !IsValid(Other) || Other->GetOwner() == this)
    {
        return;
    }

    if (Other->FindComponentByClass<UProjectileMovementComponent>())
    {
        const bool bTargetDestroyed =
            UCombatTargetLibrary::DestroyCombatTarget(
                this, Other, AircraftWreckClass);

        if (!bTargetDestroyed || !IsValid(Other) || Other->IsActorBeingDestroyed()) return;
        
        // Call the missile's Blueprint event.
        UFunction* ExplodeEvent = Other->FindFunction(TEXT("Explode"));

        if (ExplodeEvent && ExplodeEvent->NumParms == 0)
        {
            Other->ProcessEvent(ExplodeEvent, nullptr);
        }

        // Remove the projectile if Explode has not already removed it.
        if (IsValid(Other) && !Other->IsActorBeingDestroyed())
        {
            Other->Destroy();
        }
    }
}


// Update movement and gameplay state for the current frame.
void AAutonomousAircraft::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!HasAuthority() || FlightPhase == EAirPatrolPhase::Finished || IsActorBeingDestroyed()) return;

    const double Now = GetWorld()->GetTimeSeconds();

    // Choose the current mission or combat guidance.
    UpdateMission(Now);
    const bool bUseTacticalWaypoint = FlightPhase == EAirPatrolPhase::Patrolling
        && Now < TacticalCommandExpires;
    if (!bUseTacticalWaypoint) bAttackRunActive = false;
    if (IsActorBeingDestroyed() || (!bUseTacticalWaypoint && PlannedRoute.IsEmpty())) return;

    const FVector RouteGoal = bUseTacticalWaypoint ? TacticalWaypoint
        : (FlightPhase == EAirPatrolPhase::Returning && ExitLocalBounds.IsValid ? FollowExitRoute() : PlannedRoute[0]);
    if (Now >= NextTerrainCheck)
    {
        NextTerrainCheck = Now + 0.25;
        RefreshTerrainClearance();
    }
    const double Gravity = GetWorld()->GetGravityZ() * 0.01;
    AActor* AttackTarget = bUseTacticalWaypoint ? TacticalAttackTarget.Get() : nullptr;
    const bool bAligning = SortieProfile != EAircraftSortieProfile::Custom && IsValid(AttackTarget)
        && !IsAlignedForAttack(AttackTarget);
    const FAircraftFlightSettings Settings = GetFlightSettings(bUseTacticalWaypoint && bTacticalEgress, bAligning);
    if (bMissionConfigured && FlightPhase == EAirPatrolPhase::Patrolling)
        UpdateBoundaryGuidance(RouteGoal, Now, Gravity, Settings, IsValid(AttackTarget) && !bTacticalEgress);
    const FVector FlightGoal = bAvoidingBoundary ? BoundaryWaypoint : RouteGoal;

    // Advance the solver in fixed time steps.
    constexpr double Step = 1.0 / 120.0;
    Accumulator = FMath::Min(Accumulator + FMath::Max(static_cast<double>(DeltaSeconds), 0.0), 0.25);
    while (Accumulator + 1.e-9 >= Step)
    {
        Accumulator -= Step;
        const FAircraftFlightState PreviousFlight = Flight;
        if (!FAircraftFlightModel::Step(Flight, Settings, FlightGoal, SafeAltitudeCm, Gravity, Step)) {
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
        if (IsActorBeingDestroyed()) return;
        Flight.PositionCm = GetActorLocation();
        if (FlightPhase == EAirPatrolPhase::Returning && ExitLocalBounds.IsValid
            && SweptFlightBodyTouchesExit(PreviousFlight.PositionCm, *FlightBody, ExitVolumeTransform, ExitLocalBounds))
        {
            if (bShowFlightRoute)
                UE_LOG(LogTemp, Log, TEXT("%s: reached exit volume (FlightBody contact)."), *GetName());
            CompleteMission();
            return;
        }
        if (Hit.bBlockingHit)
        {
            UE_LOG(LogTemp, Warning, TEXT("%s: aircraft hit %s at %s (phase: %s)."),
                *GetName(), *GetNameSafe(Hit.GetActor()), *Hit.ImpactPoint.ToCompactString(),
                *UEnum::GetValueAsString(FlightPhase));
            CompleteMission();
            return;
        }
    }

    // Publish flight state for Blueprint and debugging.
    AirspeedKmh = Flight.VelocityMps.Size() * 3.6;
    AngleOfAttackDegrees = Flight.AlphaDegrees;
    LoadFactor = Flight.LoadFactor;
    bStalled = Flight.bStalled;
    bAttackRunActive = IsValid(AttackTarget) && CanAcceptCombatOrders() && !bFinishingEntryLeg
        && !bTacticalEgress && !bStalled && !ShouldExtendAttackRun(AttackTarget)
        && CanAttackTarget(AttackTarget) && IsAlignedForAttack(AttackTarget);
    if (bShowFlightRoute)
    {
        DrawAttackDebug(Now, Gravity, Settings, FlightGoal, bUseTacticalWaypoint);
        FVector Previous = GetActorLocation();
        const FColor Color = FlightPhase == EAirPatrolPhase::Returning ? FColor::Orange : FColor::Cyan;
        if (bUseTacticalWaypoint || bAvoidingBoundary)
        {
            FColor GoalColor = FColor::Blue;
            if (bAvoidingBoundary) GoalColor = FColor::Yellow;
            else if (bTacticalEgress && !bRepositioningForAttack) GoalColor = FColor::Magenta;
            else if (bAttackRunActive) GoalColor = FColor::Red;
            DrawDebugLine(GetWorld(), Previous, Previous + Flight.Orientation.GetAxisX() * 4000.0,
                FColor::White, false, 0.0f, 0, 6.0f);
            DrawDebugLine(GetWorld(), Previous, FlightGoal, GoalColor, false, 0.0f, 0, 10.0f);
            DrawDebugSphere(GetWorld(), FlightGoal, 1000.0f, 8, GoalColor, false, 0.0f);
            return;
        }
        if (FlightPhase == EAirPatrolPhase::Returning)
        {
            DrawDebugLine(GetWorld(), Previous, FlightGoal, FColor::White, false, 0.0f, 0, 4.0f);
            DrawDebugSphere(GetWorld(), FlightGoal, 500.0f, 8, FColor::White, false, 0.0f);
        }
        int32 FirstPoint = 0;
        if (FlightPhase == EAirPatrolPhase::Returning && ExitLocalBounds.IsValid)
            FirstPoint = ReturnSegment + 1;
        for (int32 Index = FirstPoint; Index < PlannedRoute.Num(); ++Index)
        {
            const FVector& Point = PlannedRoute[Index];
            const bool bApproachMarker = FlightPhase == EAirPatrolPhase::Returning && Index + 1 < PlannedRoute.Num();
            const FColor PointColor = bApproachMarker ? (Index == 0 ? FColor::Green : FColor::Cyan) : Color;
            DrawDebugLine(GetWorld(), Previous, Point, PointColor, false, 0.0f, 0, 10.0f);
            DrawDebugSphere(GetWorld(), Point, 1000.0f, 8, PointColor, false, 0.0f);
            Previous = Point;
        }
    }
}


// Finish mission state and destroy the aircraft actor.
void AAutonomousAircraft::CompleteMission()
{
    ResumePatrol();
    FlightPhase = EAirPatrolPhase::Finished;
    PlannedRoute.Reset();
    Destroy();
}


// Clear timers, bindings and temporary state when play ends.
void AAutonomousAircraft::EndPlay(const EEndPlayReason::Type Reason)
{
    PlannedRoute.Reset();
    Super::EndPlay(Reason);
}


// Check authority, mission phase, missile class, and remaining ammunition.
bool AAutonomousAircraft::CanAcceptCombatOrders() const
{
    return HasAuthority() && GetWorld() && !IsActorBeingDestroyed()
        && FlightPhase == EAirPatrolPhase::Patrolling && AttackMissileClass && MissilesRemaining > 0;
}


// Resolve the minimum launch distance for the current profile.
double AAutonomousAircraft::GetAttackMinRangeMeters() const
{
    if (SortieProfile == EAircraftSortieProfile::Typhoon) return FMath::Max(MinLaunchRangeMeters, 850.0);
    return bUsesTightPatrolLimits ? FMath::Min(MinLaunchRangeMeters, 350.0) : MinLaunchRangeMeters;
}


// Check whether the target is too close for the current launch rules.
bool AAutonomousAircraft::IsInsideAttackMinRange(const AActor* Target) const
{
    const FVector ToTarget = Target->GetActorLocation() - GetMissileLaunchPosition();
    const double Distance = SortieProfile == EAircraftSortieProfile::Typhoon ? ToTarget.Size2D() : ToTarget.Size();
    return Distance < GetAttackMinRangeMeters() * 100.0;
}


// Compute the target separation required before another attack run.
double AAutonomousAircraft::GetJetReentryDistanceCm() const
{
    const double DesiredDistance = SortieProfile == EAircraftSortieProfile::Typhoon ? 140000.0 : 90000.0;
    if (!bMissionConfigured) return DesiredDistance;

    double FarthestDistance = 0.0;
    for (const double X : { -0.8, 0.8 })
    {
        for (const double Y : { -0.8, 0.8 })
        {
            const FVector Corner = PatrolTransform.TransformPosition(FVector(PatrolHalfExtent.X * X, PatrolHalfExtent.Y * Y, 0.0));
            FarthestDistance = FMath::Max(FarthestDistance, FVector::Dist2D(Corner, LastLaunchTarget));
        }
    }
    return FMath::Min(DesiredDistance, FarthestDistance * 0.85);
}


// Validate the target actor, attack tag, world, and search distance.
bool AAutonomousAircraft::CanAttackTarget(const AActor* Target) const
{
    return IsValid(Target) && !Target->IsActorBeingDestroyed() && Target != this
        && Target->GetWorld() == GetWorld() && Target->GetRootComponent() && !AttackTargetTag.IsNone()
        && Target->ActorHasTag(AttackTargetTag)
        && FVector::DistSquared(GetActorLocation(), Target->GetActorLocation())
        <= FMath::Square(FMath::Max(TargetSearchRangeMeters, 1.0) * 100.0);
}


// Find the nearest eligible actor carrying the configured attack tag.
// The actor must carry the configured tag and remain inside the search radius.
AActor* AAutonomousAircraft::FindAttackTarget() const
{
    const bool bDebugSearch = bShowFlightRoute && HasAuthority() && GetWorld();
    if (bDebugSearch)
    {
        DebugLastTargetSearchTime = GetWorld()->GetTimeSeconds();
        DebugTargetSearch = AttackTargetTag.IsNone() ? TEXT("attack tag unset") : TEXT("combat unavailable");
    }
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
    if (bDebugSearch)
    {
        DebugTargetSearch = FString::Printf(TEXT("%s | tag %s | %d tagged | search %.0f m"),
            *GetNameSafe(Nearest), *AttackTargetTag.ToString(), Candidates.Num(), TargetSearchRangeMeters);
    }
    return Nearest;
}


// Check whether cooldown, separation, or repositioning requires an egress leg.
bool AAutonomousAircraft::ShouldExtendAttackRun(AActor* Target) const
{
    const double Now = GetWorld()->GetTimeSeconds();
    const bool bFinishingEgress = SortieProfile != EAircraftSortieProfile::Custom && EgressWaypoint.IsSet();
    return CanAcceptCombatOrders() && (Now < NextAttackTime || Now < AttackRepositionUntil || bFinishingEgress
        || bWaitingForJetSeparation || (!bFinishingEntryLeg && CanAttackTarget(Target) && IsInsideAttackMinRange(Target)));
}


// Resolve the launch arrow position or a safe nose-offset fallback.
FVector AAutonomousAircraft::GetMissileLaunchPosition() const
{
    if (IsValid(MissileLaunchPoint)) return MissileLaunchPoint->GetComponentLocation();

    const double NoseOffset = FlightBody->GetScaledBoxExtent().X + 100.0;
    return GetActorLocation() + GetActorForwardVector() * NoseOffset;
}


// Compare the aircraft course and nose direction with the target bearing.
// Both the nose direction and horizontal velocity must point toward the target.
bool AAutonomousAircraft::IsAlignedForAttack(const AActor* Target) const
{
    const FVector ToTarget = (Target->GetActorLocation() - Flight.PositionCm).GetSafeNormal2D();
    const double CourseAlignment = FVector::DotProduct(Flight.VelocityMps.GetSafeNormal2D(), ToTarget);
    const double NoseAlignment = FVector::DotProduct(Flight.Orientation.GetAxisX().GetSafeNormal2D(), ToTarget);
    const double MinAlignment = FMath::Cos(FMath::DegreesToRadians(AttackHorizontalAngleDegrees));
    return CourseAlignment >= MinAlignment && NoseAlignment >= MinAlignment;
}


// Check whether the aircraft can launch at this target.
// This includes approach alignment, range, terrain height and line of sight.
bool AAutonomousAircraft::CanLaunchAttackMissile(AActor* Target) const
{
    if (!CanAcceptCombatOrders()) return ReportLaunchCheck(TEXT("Combat unavailable (phase, missile class or ammo)"), Target);

    if (!CanAttackTarget(Target)) return ReportLaunchCheck(TEXT("No valid tagged target in search range"), Target);

    if (bFinishingEntryLeg) return ReportLaunchCheck(TEXT("Finishing entry"), Target);

    if (ShouldExtendAttackRun(Target)) return ReportLaunchCheck(TEXT("Too close, on cooldown or repositioning"), Target);

    if (bStalled) return ReportLaunchCheck(TEXT("Aircraft stalled"), Target);

    if (!bAttackRunActive || TacticalAttackTarget.Get() != Target || bTacticalEgress
        || GetWorld()->GetTimeSeconds() >= TacticalCommandExpires
        || !IsAlignedForAttack(Target))
        return ReportLaunchCheck(TEXT("No active aligned attack run"), Target);
    double GroundZ = GroundHeightAt(GetActorLocation());
    if (SortieProfile != EAircraftSortieProfile::Custom && GroundZ <= -100000000.0)
    {
        // Try nearby terrain first. On a ground strike over a map gap, use the
        // target's ground level when the aircraft has no terrain below it.
        const FVector Offsets[] = { FVector(1000.0, 0.0, 0.0), FVector(-1000.0, 0.0, 0.0),
            FVector(0.0, 1000.0, 0.0), FVector(0.0, -1000.0, 0.0) };
        for (const FVector& Offset : Offsets)
            GroundZ = FMath::Max(GroundZ, GroundHeightAt(GetActorLocation() + Offset));
        if (GroundZ <= -100000000.0)
            GroundZ = GroundHeightAt(Target->GetActorLocation());
    }

    // Check altitude above the ground rather than absolute world height.
    if (GroundZ <= -100000000.0) return ReportLaunchCheck(TEXT("Ground trace missed below aircraft and no fallback ground found"), Target);

    const double AltitudeMeters = (GetActorLocation().Z - GroundZ) * 0.01;
    double MinAltitude = MinLaunchAltitudeMeters;
    if (bUsesTightPatrolLimits)
    {
        const double CeilingZ = PatrolTransform.TransformPosition(FVector(0, 0, PatrolHalfExtent.Z * 0.85)).Z;
        const double TightMinAltitude = SortieProfile == EAircraftSortieProfile::Typhoon
            ? FMath::Max(170.0, (CeilingZ - GroundZ) * 0.007) : 170.0;
        MinAltitude = FMath::Min(MinAltitude, TightMinAltitude);
    }
    if (SortieProfile != EAircraftSortieProfile::F18 && AltitudeMeters < MinAltitude) return ReportLaunchCheck(TEXT("Below minimum launch altitude"), Target);

    if (AltitudeMeters > MaxLaunchAltitudeMeters) return ReportLaunchCheck(TEXT("Above maximum launch altitude"), Target);

    // Measure launch geometry from the missile spawn point.
    const FVector LaunchPosition = GetMissileLaunchPosition();
    const FVector ToTarget = Target->GetActorLocation() - LaunchPosition;
    const double DistanceMeters = ToTarget.Size() * 0.01;
    if (IsInsideAttackMinRange(Target) || DistanceMeters > MaxLaunchRangeMeters)
        return ReportLaunchCheck(TEXT("Outside missile range"), Target);

    // The missile spawns aimed at the target. Check its ground-strike elevation
    // separately from the aircraft's horizontal nose and course alignment.
    if (SortieProfile == EAircraftSortieProfile::Custom)
    {
        const double ConeAngle = FMath::DegreesToRadians(FMath::Clamp(LaunchConeHalfAngleDegrees, 1.0, 89.0));
        if (FVector::DotProduct(GetActorForwardVector(), ToTarget.GetSafeNormal()) < FMath::Cos(ConeAngle))
            return ReportLaunchCheck(TEXT("Outside missile launch cone"), Target);
    }
    else
    {
        const double Elevation = FMath::RadiansToDegrees(FMath::Atan2(FMath::Abs(ToTarget.Z), ToTarget.Size2D()));
        if (Elevation > FMath::Clamp(MaxLaunchElevationDegrees, 1.0, 89.0))
            return ReportLaunchCheck(TEXT("Target elevation too steep"), Target);
    }
    FCollisionQueryParams Query(SCENE_QUERY_STAT(AircraftLaunchSight), false, this);
    Query.AddIgnoredActor(Target);
    if (GetWorld()->LineTraceTestByChannel(LaunchPosition, Target->GetActorLocation(), ECC_Visibility, Query))
        return ReportLaunchCheck(TEXT("Line of sight blocked"), Target);
    return ReportLaunchCheck(nullptr, Target);
}


// Record the launch decision and emit throttled diagnostic output.
bool AAutonomousAircraft::ReportLaunchCheck(const TCHAR* Blocker, const AActor* Target) const
{
    if (bShowFlightRoute && HasAuthority() && GetWorld())
    {
        const FName Status(Blocker ? Blocker : TEXT("Ready to fire"));
        const double Now = GetWorld()->GetTimeSeconds();
        LastLaunchCheckStatus = Status;
        DebugLastLaunchCheckTime = Now;
        if (Status != LastLoggedLaunchCheckStatus && Now >= NextLaunchCheckLogTime)
        {
            LastLoggedLaunchCheckStatus = Status;
            NextLaunchCheckLogTime = Now + 0.75;
            const double RangeMeters = IsValid(Target)
                ? FVector::Dist(GetMissileLaunchPosition(), Target->GetActorLocation()) * 0.01 : 0.0;
            UE_LOG(LogTemp, Log, TEXT("AirAttack %s: %s | Target=%s | Range=%.0f m | Run=%d | Ammo=%d"),
                *GetName(), *Status.ToString(), *GetNameSafe(Target), RangeMeters, bAttackRunActive, MissilesRemaining);
        }
    }
    return Blocker == nullptr;
}


// Launch a missile and update ammunition and cooldown.
// A successful spawn consumes one missile and starts the cooldown.
bool AAutonomousAircraft::TryLaunchAttackMissile(AActor* Target)
{
    if (!CanLaunchAttackMissile(Target)) return false;

    // Measure launch geometry from the missile spawn point.
    const FVector LaunchPosition = GetMissileLaunchPosition();
    const FTransform SpawnTransform((Target->GetActorLocation() - LaunchPosition).Rotation(), LaunchPosition);
    auto* Missile = GetWorld()->SpawnActorDeferred<AEnemyAircraftMissile>(AttackMissileClass,
        SpawnTransform, this, this, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
    if (!IsValid(Missile)) return ReportLaunchCheck(TEXT("Missile spawn failed"), Target);

    FlightBody->IgnoreActorWhenMoving(Missile, true);
    Missile->ConfigureLaunch(Target, bMissileRequiresLauncher);
    --MissilesRemaining;
    const double Now = GetWorld()->GetTimeSeconds();
    NextAttackTime = Now + FMath::Max(AttackCooldownSeconds, 1.0);
    ResumePatrol();
    NextBoundaryCheck = 0.0;
    AttackRepositionUntil = 0.0;
    bRepositioningForAttack = false;
    bEgressLegFinished = false;
    if (SortieProfile != EAircraftSortieProfile::Custom && MissilesRemaining > 0)
    {
        ContinueAttackUntil = NextAttackTime + 75.0;
        const double RemainingMissionTime = ContinueAttackUntil - Now + FMath::Max(ReturnTimeoutSeconds, 10.0) + 5.0;
        SetLifeSpan(static_cast<float>(FMath::Max(static_cast<double>(GetLifeSpan()), RemainingMissionTime)));
    }
    LastLaunchTarget = Target->GetActorLocation();
    bWaitingForJetSeparation = MissilesRemaining > 0
        && (SortieProfile == EAircraftSortieProfile::Typhoon || SortieProfile == EAircraftSortieProfile::F18);
    EgressWaypoint.Reset();
    StalledEgressWaypoint.Reset();
    NextEgressPlanTime = 0.0;
    bFollowingF18ReentryPoint = false;
    bTryF18ReentryZone = bWaitingForJetSeparation
        && SortieProfile == EAircraftSortieProfile::F18 && F18ReentryBounds.IsValid;
    ApproachHeightVariationMeters = ManeuverRandom.FRandRange(-25.0, 25.0);
    UGameplayStatics::FinishSpawningActor(Missile, SpawnTransform);
    if (bShowFlightRoute)
        UE_LOG(LogTemp, Log, TEXT("AirAttack %s: launched missile at %s | Ammo=%d"), *GetName(), *GetNameSafe(Target), MissilesRemaining);
    if (MissilesRemaining == 0) RequestReturn();
    return true;
}


// Validate and activate a temporary combat waypoint.
// The command expires unless the AI refreshes it.
bool AAutonomousAircraft::SetCombatWaypoint(FVector Waypoint, bool bEgress, bool bAligning, AActor* AttackTarget,
    const TCHAR** OutRejection)
{
    const auto Reject = [OutRejection](const TCHAR* Reason)
        {
            if (OutRejection) *OutRejection = Reason;
            return false;
        };
    if (Waypoint.ContainsNaN()) return Reject(TEXT("invalid waypoint coordinates"));

    if (bMissionConfigured) Waypoint = ClampToPatrolZone(Waypoint, 0.85);
    if (!PrepareAirLeg(GetActorLocation(), Waypoint)) return Reject(TEXT("terrain check rejected air leg"));

    if (bMissionConfigured && PatrolClearance(Waypoint) < 0.0) return Reject(TEXT("waypoint outside patrol zone"));

    const double Horizon = AttackTarget ? AttackBoundaryLookAheadSeconds : 4.0;
    if (bUsesTightPatrolLimits && PredictPatrolClearance(Waypoint, Horizon, GetWorld()->GetGravityZ() * 0.01,
        GetFlightSettings(bEgress, bAligning)) < 0.0)
        return Reject(TEXT("predicted path failed patrol clearance"));
    TacticalWaypoint = Waypoint;
    if (bEgress || TacticalAttackTarget.Get() != AttackTarget
        || GetWorld()->GetTimeSeconds() >= TacticalCommandExpires) bAttackRunActive = false;
    TacticalAttackTarget = AttackTarget;
    bTacticalEgress = bEgress;
    TacticalCommandExpires = GetWorld()->GetTimeSeconds() + 1.25;
    return true;
}


// Report the result of planning an attack approach.
bool AAutonomousAircraft::RecordAttackApproach(bool bAccepted, const TCHAR* Status)
{
    if (bShowFlightRoute)
    {
        const FName NewStatus(Status);
        if (NewStatus != DebugApproachStatus)
        {
            UE_LOG(LogTemp, Log, TEXT("AirApproach %s: %s | Target=%s | Accepted=%d"),
                *GetName(), Status, *GetNameSafe(DebugApproachTarget.Get()), bAccepted);
            DebugApproachStatus = NewStatus;
        }
    }
    return bAccepted;
}


// Draw the current launch limits and flight diagnostics.
void AAutonomousAircraft::DrawAttackDebug(double Now, double Gravity, const FAircraftFlightSettings& Settings,
    const FVector& FlightGoal, bool bUseTacticalWaypoint)
{
    if (Now < NextAttackDebugTime) return;

    constexpr float Lifetime = 0.25f;
    NextAttackDebugTime = Now + Lifetime;

    UWorld* World = GetWorld();
    const FVector Origin = Flight.PositionCm;
    const FVector Launch = GetMissileLaunchPosition();
    const FVector Nose = Flight.Orientation.GetAxisX().GetSafeNormal2D();
    const FVector Course = Flight.VelocityMps.GetSafeNormal2D();
    const double Radius = FMath::Max(MaxLaunchRangeMeters, 0.0) * 100.0;
    const auto DrawHorizontalSector = [&](const FVector& Direction, const FColor& Color)
        {
            if (Direction.IsNearlyZero()) return;

            const FVector Left = Origin + Direction.RotateAngleAxis(-AttackHorizontalAngleDegrees, FVector::UpVector) * Radius;
            DrawDebugLine(World, Origin, Left, Color, false, Lifetime, 0, 8.0f);
            FVector Previous = Left;
            constexpr int32 Segments = 12;
            for (int32 Index = 1; Index <= Segments; ++Index)
            {
                const double Angle = FMath::Lerp(-AttackHorizontalAngleDegrees, AttackHorizontalAngleDegrees,
                    static_cast<double>(Index) / Segments);
                const FVector Point = Origin + Direction.RotateAngleAxis(Angle, FVector::UpVector) * Radius;
                DrawDebugLine(World, Previous, Point, Color, false, Lifetime, 0, 8.0f);
                Previous = Point;
            }
            DrawDebugLine(World, Origin, Previous, Color, false, Lifetime, 0, 8.0f);
        };
    DrawHorizontalSector(Nose, FColor::White);
    DrawHorizontalSector(Course, FColor::Cyan);

    const bool bRecentApproach = !DebugApproachStatus.IsNone() && Now - DebugLastApproachTime < 2.0;
    const bool bAttackLeg = bUseTacticalWaypoint && !bTacticalEgress && TacticalAttackTarget.IsValid();
    const AActor* Target = bAttackLeg ? TacticalAttackTarget.Get() : (bRecentApproach ? DebugApproachTarget.Get() : nullptr);
    if (Target)
    {
        DrawDebugLine(World, Launch, Target->GetActorLocation(), FColor::Silver, false, Lifetime, 0, 8.0f);
    }

    if (SortieProfile == EAircraftSortieProfile::Custom)
    {
        const double Angle = FMath::DegreesToRadians(FMath::Clamp(LaunchConeHalfAngleDegrees, 1.0, 89.0));
        DrawDebugCone(World, Launch, GetActorForwardVector(), Radius, Angle, Angle, 16, FColor::Orange,
            false, Lifetime, 0, 8.0f);
    }
    else
    {
        FVector Aim = Target ? (Target->GetActorLocation() - Launch).GetSafeNormal2D() : Nose;
        if (Aim.IsNearlyZero()) Aim = FVector::ForwardVector;
        const double Elevation = FMath::DegreesToRadians(FMath::Clamp(MaxLaunchElevationDegrees, 1.0, 89.0));
        const FVector Flat = Aim * FMath::Cos(Elevation);
        const FVector Vertical = FVector::UpVector * FMath::Sin(Elevation);
        DrawDebugLine(World, Launch, Launch + (Flat + Vertical) * Radius, FColor::Orange, false, Lifetime, 0, 8.0f);
        DrawDebugLine(World, Launch, Launch + (Flat - Vertical) * Radius, FColor::Orange, false, Lifetime, 0, 8.0f);
    }

    if (bAttackLeg)
    {
        DrawDebugSphere(World, TacticalWaypoint, 500.0f, 8, FColor::Green, false, Lifetime, 0, 12.0f);
        FAircraftFlightState Prediction = Flight;
        FVector Previous = Origin;
        constexpr double PredictionStep = 1.0 / 60.0;
        constexpr int32 Steps = 180;
        const FColor PathColor = bAvoidingBoundary ? FColor::Yellow : FColor::Green;
        for (int32 Step = 1; Step <= Steps; ++Step)
        {
            if (!FAircraftFlightModel::Step(Prediction, Settings, FlightGoal, SafeAltitudeCm, Gravity, PredictionStep)) break;
            if (bMissionConfigured && PatrolClearance(Prediction.PositionCm) < 0.0) break;
            if (Step % 6 == 0)
            {
                DrawDebugLine(World, Previous, Prediction.PositionCm, PathColor, false, Lifetime, 0, 20.0f);
                Previous = Prediction.PositionCm;
            }
        }
    }

    const FString Approach = bRecentApproach ? DebugApproachStatus.ToString() : FString(TEXT("no recent Approach command"));
    const FString LaunchStatus = !LastLaunchCheckStatus.IsNone() && Now - DebugLastLaunchCheckTime < 2.0
        ? LastLaunchCheckStatus.ToString() : FString(TEXT("no recent launch check"));
    const FString Search = !DebugTargetSearch.IsEmpty() && Now - DebugLastTargetSearchTime < 2.0
        ? DebugTargetSearch : FString(TEXT("no recent native search"));
    FString TargetStatus = GetNameSafe(Target);
    if (Target)
    {
        const FVector FlatToTarget = (Target->GetActorLocation() - Origin).GetSafeNormal2D();
        const auto AngleToTarget = [&FlatToTarget](const FVector& Direction)
            {
                return FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(
                    FVector::DotProduct(Direction, FlatToTarget), -1.0, 1.0)));
            };
        TargetStatus += FString::Printf(TEXT(" | %.0f m | nose %.0f deg | course %.0f deg"),
            FVector::Dist(Launch, Target->GetActorLocation()) * 0.01, AngleToTarget(Nose), AngleToTarget(Course));
    }
    DrawDebugString(World, Origin + FVector(0.0, 0.0, 1000.0),
        FString::Printf(TEXT("%s | %s | Ammo %d | Missile %s\nNative search: %s\nTarget: %s\nApproach: %s\nLaunch: %s"),
            *GetName(), *UEnum::GetValueAsString(FlightPhase), MissilesRemaining, *GetNameSafe(AttackMissileClass.Get()),
            *Search, *TargetStatus, *Approach, *LaunchStatus),
        nullptr, FColor::White, Lifetime);
}


// Plan an approach that aligns the aircraft with its attack target.
bool AAutonomousAircraft::FlyAttackApproach(AActor* Target, double AttackAltitudeMeters)
{
    if (bShowFlightRoute && HasAuthority() && GetWorld())
    {
        DebugApproachTarget = Target;
        DebugLastApproachTime = GetWorld()->GetTimeSeconds();
    }
    if (!CanAcceptCombatOrders())
        return RecordAttackApproach(false, TEXT("combat unavailable (phase, missile class or ammo)"));
    if (!CanAttackTarget(Target))
        return RecordAttackApproach(false, TEXT("no valid tagged target in search range"));
    if (ShouldExtendAttackRun(Target))
        return RecordAttackApproach(false, TEXT("too close, cooldown or repositioning"));
    EgressWaypoint.Reset();
    const FVector TargetPosition = Target->GetActorLocation();
    const FVector ApproachDirection = (TargetPosition - GetActorLocation()).GetSafeNormal2D();
    if (ApproachDirection.IsNearlyZero()) return RecordAttackApproach(false, TEXT("no horizontal direction to target"));

    const bool bNamedProfile = SortieProfile != EAircraftSortieProfile::Custom;
    const bool bLiningUp = bNamedProfile && !IsAlignedForAttack(Target);
    const double TargetGroundZ = GroundHeightAt(TargetPosition);
    switch (SortieProfile)
    {
    case EAircraftSortieProfile::Typhoon: AttackAltitudeMeters = 620.0; break;
    case EAircraftSortieProfile::F18: AttackAltitudeMeters = 160.0; break;
    case EAircraftSortieProfile::Drone: AttackAltitudeMeters = 240.0; break;
    case EAircraftSortieProfile::Custom: break;
    }
    if (SortieProfile != EAircraftSortieProfile::Custom) AttackAltitudeMeters += ApproachHeightVariationMeters;
    const double AttackHeight = FMath::Max(TargetGroundZ, TargetPosition.Z) + FMath::Max(AttackAltitudeMeters, 1.0) * 100.0;
    const double FlyThroughDistance = bUsesTightPatrolLimits ? 30000.0 : 100000.0;
    if (!bNamedProfile)
    {
        FVector Waypoint = TargetPosition + ApproachDirection * FlyThroughDistance;
        Waypoint.Z = AttackHeight;
        const TCHAR* Rejection = nullptr;
        if (!SetCombatWaypoint(Waypoint, false, false, Target, &Rejection))
            return RecordAttackApproach(false, Rejection);
        bFinishingEntryLeg = false;
        return RecordAttackApproach(true, TEXT("waypoint accepted"));
    }

    const FVector Heading = Flight.VelocityMps.GetSafeNormal2D();
    const double Speed = Flight.VelocityMps.Size2D();
    const FAircraftFlightSettings Settings = GetFlightSettings(false, bLiningUp);
    const double Bank = FMath::DegreesToRadians(FMath::Clamp(Settings.MaxBankDegrees, 5.0, 78.0));
    const double Gravity = FMath::Max(FMath::Abs(GetWorld()->GetGravityZ()) * 0.01, 0.01);
    const double MaxLateralAcceleration = Gravity * FMath::Tan(Bank);
    const double TurnAcceleration = Settings.CourseTurnRateDegrees > 0.0
        ? FMath::Max(MaxLateralAcceleration, FMath::Min(Speed * FMath::DegreesToRadians(Settings.CourseTurnRateDegrees) * 0.8,
            MaxLateralAcceleration + Gravity * FAircraftFlightModel::CourseAssistMaxG))
        : MaxLateralAcceleration;
    const double BankLimitedRadius = FMath::Square(Speed) / TurnAcceleration;
    const double GuidanceRadius = 0.5 * FMath::Max(500.0,
        Speed * FMath::Max(Settings.GuidanceLookAheadSeconds, 2.0)) / Settings.HorizontalGuidanceGain;
    const double TurnRadiusCm = 100.0 * (Settings.CourseTurnRateDegrees > 0.0
        ? BankLimitedRadius : FMath::Max(BankLimitedRadius, GuidanceRadius));

    // A fly-through point can be unusable even though there is room for a
    // short approach on the near side of the target.
    const double TargetDistance = FVector::Dist2D(Flight.PositionCm, TargetPosition);
    const double NearSideOffset = FMath::Min(FlyThroughDistance * 0.5, TargetDistance * 0.35);
    const double Offsets[] = { FlyThroughDistance, FlyThroughDistance * 0.5, 0.0, -NearSideOffset };
    bool bNeedsSeparation = false;
    const TCHAR* LastRejection = TEXT("no usable approach waypoint");
    for (const double Offset : Offsets)
    {
        FVector Waypoint = TargetPosition + ApproachDirection * Offset;
        Waypoint.Z = AttackHeight;
        if (bMissionConfigured) Waypoint = ClampToPatrolZone(Waypoint, 0.85);
        const FVector ToGoal = Waypoint - Flight.PositionCm;
        const FVector GoalDirection = ToGoal.GetSafeNormal2D();
        const double Alignment = FVector::DotProduct(Heading, GoalDirection);
        const double Side = FMath::Abs(FVector::CrossProduct(Heading, GoalDirection).Z);
        const double MinTurnDistance = TurnRadiusCm * FMath::Max(2.0 * Side, Alignment < 0.0 ? 1.0 : 0.0);
        if (GoalDirection.IsNearlyZero() || ToGoal.Size2D() < MinTurnDistance)
        {
            bNeedsSeparation = true;
            continue;
        }

        // Clipping at the side of the box can move the point off the attack line.
        if (FVector::DotProduct(GoalDirection, ApproachDirection) < 0.98)
        {
            LastRejection = TEXT("patrol boundary moved waypoint off approach line");
            continue;
        }
        if (!SetCombatWaypoint(Waypoint, false, bLiningUp, Target, &LastRejection)) continue;
        bFinishingEntryLeg = false;
        bRepositioningForAttack = false;
        return RecordAttackApproach(true, bLiningUp ? TEXT("waypoint accepted, aligning") : TEXT("waypoint accepted"));
    }

    const double Now = GetWorld()->GetTimeSeconds();
    const FVector PreviousLeg = TacticalWaypoint - Flight.PositionCm;
    if (!bTacticalEgress && Now < TacticalCommandExpires && TacticalAttackTarget.Get() == Target
        && FVector::DotProduct(Heading, PreviousLeg.GetSafeNormal2D()) >= 0.5
        && PreviousLeg.Size2D() >= FMath::Max(10000.0, Speed * 100.0)
        && SetCombatWaypoint(TacticalWaypoint, false, bLiningUp, Target))
    {
        return RecordAttackApproach(true, TEXT("continuing previous approach waypoint"));
    }

    // Reposition after any failed approach plan. Previously only a turn
    // envelope failure took this branch; terrain and zone failures fell back to patrol.
    if (!bFinishingEntryLeg)
    {
        bRepositioningForAttack = true;
        LastLaunchTarget = TargetPosition;
        if (PlanAttackEgress())
        {
            const double SeparationTime = FMath::Clamp(TurnRadiusCm * 0.01 / FMath::Max(Speed, 10.0), 5.0, 10.0);
            AttackRepositionUntil = Now + SeparationTime;
            bEgressLegFinished = false;
            return RecordAttackApproach(true, bNeedsSeparation
                ? TEXT("repositioning: approach inside turn envelope")
                : TEXT("repositioning: approach waypoint rejected"));
        }
        bRepositioningForAttack = false;
    }
    return RecordAttackApproach(false, bNeedsSeparation
        ? TEXT("target inside turn envelope") : LastRejection);
}


// Follow or replan an egress leg before another attack attempt.
// Cooldown and target separation are checked before another attack run.
bool AAutonomousAircraft::FlyAttackEgress()
{
    if (!CanAcceptCombatOrders() || bFinishingEntryLeg) return false;

    const double CommandTime = GetWorld()->GetTimeSeconds();
    if (bTryF18ReentryZone)
    {
        bTryF18ReentryZone = false;
        bFollowingF18ReentryPoint = PlanF18ReentryPoint();
        if (bFollowingF18ReentryPoint) return true;

        if (bShowFlightRoute)
            UE_LOG(LogTemp, Log, TEXT("%s: Reentry fallback (no usable point in F18 Reentry Zone)."), *GetName());
    }
    if (bWaitingForJetSeparation && !bFollowingF18ReentryPoint
        && FVector::Dist2D(Flight.PositionCm, LastLaunchTarget) >= GetJetReentryDistanceCm())
        bWaitingForJetSeparation = false;
    if (SortieProfile != EAircraftSortieProfile::Custom
        && !bWaitingForJetSeparation && CommandTime >= NextAttackTime && CommandTime >= AttackRepositionUntil && !EgressWaypoint.IsSet())
    {
        const AActor* Target = SortieProfile == EAircraftSortieProfile::Typhoon ? TacticalAttackTarget.Get() : nullptr;
        if (!CanAttackTarget(Target)) Target = FindAttackTarget();
        if (IsValid(Target) && IsInsideAttackMinRange(Target))
        {
            AttackRepositionUntil = CommandTime + 5.0;
            ResumePatrol();
            bRepositioningForAttack = true;
            bEgressLegFinished = false;
            LastLaunchTarget = Target->GetActorLocation();
            bWaitingForJetSeparation = SortieProfile == EAircraftSortieProfile::Typhoon
                && FVector::Dist2D(Flight.PositionCm, LastLaunchTarget) < GetJetReentryDistanceCm();
            EgressWaypoint.Reset();
            StalledEgressWaypoint.Reset();
            NextEgressPlanTime = 0.0;
        }
    }
    if (SortieProfile != EAircraftSortieProfile::Custom
        && (CommandTime < NextAttackTime || CommandTime < AttackRepositionUntil || EgressWaypoint.IsSet() || bWaitingForJetSeparation))
    {
        if (bEgressLegFinished && !bWaitingForJetSeparation)
        {
            ResumePatrol();
            return true;
        }
        const bool bJet = SortieProfile == EAircraftSortieProfile::F18 || SortieProfile == EAircraftSortieProfile::Typhoon;
        if (EgressWaypoint.IsSet())
        {
            const double Now = GetWorld()->GetTimeSeconds();
            const double SpeedCmPerSecond = Flight.VelocityMps.Size2D() * 100.0;
            const double Distance = bFollowingF18ReentryPoint
                ? FVector::Dist(Flight.PositionCm, EgressWaypoint.GetValue())
                : FVector::Dist2D(Flight.PositionCm, EgressWaypoint.GetValue());
            const double ReachedDistance = bFollowingF18ReentryPoint
                ? FMath::Clamp(SpeedCmPerSecond * 0.35, 2500.0, 6000.0)
                : (bJet ? FMath::Max(7500.0, SpeedCmPerSecond * 2.0) : Flight.VelocityMps.Size() * 150.0);

            // Track lateral progress separately from arrival, which still requires altitude.
            const double ProgressDistance = FVector::Dist2D(Flight.PositionCm, EgressWaypoint.GetValue());
            if (ProgressDistance <= EgressBestDistanceCm - 2000.0)
            {
                EgressBestDistanceCm = ProgressDistance;
                LastEgressProgressTime = Now;
            }
            const double ProgressTimeout = bFollowingF18ReentryPoint ? 10.0 : 5.0;
            const bool bStalledEgress = Now - LastEgressProgressTime >= ProgressTimeout;
            const bool bNeedsWaypoint = Distance > ReachedDistance;
            if (bNeedsWaypoint && !bStalledEgress
                && SetCombatWaypoint(EgressWaypoint.GetValue(), true)) return true;

            const bool bF18PointRejected = bFollowingF18ReentryPoint && bNeedsWaypoint;
            if (bStalledEgress || bF18PointRejected)
            {
                StalledEgressWaypoint = EgressWaypoint;
                if (bShowFlightRoute && bStalledEgress && !bFollowingF18ReentryPoint)
                    UE_LOG(LogTemp, Log, TEXT("%s: replanning combat egress after five seconds without progress."), *GetName());
            }
            if (bStalledEgress || bF18PointRejected || !bNeedsWaypoint)
            {
                if (bFollowingF18ReentryPoint)
                {
                    bFollowingF18ReentryPoint = false;
                    if (!bNeedsWaypoint) bWaitingForJetSeparation = false;
                    if (bShowFlightRoute)
                    {
                        const TCHAR* Status = !bNeedsWaypoint ? TEXT("Reentry point reached")
                            : bStalledEgress ? TEXT("Reentry fallback (no progress)")
                            : TEXT("Reentry fallback (leg rejected)");
                        UE_LOG(LogTemp, Log, TEXT("%s: %s | horizontal=%.0f m | vertical=%.0f m."),
                            *GetName(), Status, ProgressDistance * 0.01,
                            FMath::Abs(Flight.PositionCm.Z - EgressWaypoint.GetValue().Z) * 0.01);
                    }
                }
                EgressWaypoint.Reset();
                ResumePatrol();
                if (!bWaitingForJetSeparation
                    && (Distance <= ReachedDistance || (Now >= NextAttackTime && Now >= AttackRepositionUntil)))
                {
                    if (bRepositioningForAttack) AttackRepositionUntil = 0.0;
                    bEgressLegFinished = true;
                    return true;
                }
            }
        }
        if (PlanAttackEgress()) return true;

        if (bTacticalEgress && GetWorld()->GetTimeSeconds() < TacticalCommandExpires) return true;

        ResumePatrol();
        return true;
    }
    if (bUsesTightPatrolLimits)
    {
        ResumePatrol();
        return true;
    }
    FVector Waypoint = GetActorLocation() + GetActorForwardVector().GetSafeNormal2D() * 150000.0;
    return SetCombatWaypoint(Waypoint, true);
}


// Sample a usable point in the assigned F18 reentry volume.
// Candidate points stay inside the assigned volume and must have a clear flight leg.
bool AAutonomousAircraft::PlanF18ReentryPoint()
{
    const FVector AircraftLocal = F18ReentryTransform.InverseTransformPosition(Flight.PositionCm);
    const FVector Center = AircraftLocal.BoundToBox(F18ReentryBounds.Min, F18ReentryBounds.Max);
    const FVector HalfExtent = F18ReentryBounds.GetExtent();
    const FVector SampleRadius = HalfExtent * 0.4;
    const FVector Min = (Center - SampleRadius).ComponentMax(F18ReentryBounds.Min);
    const FVector Max = (Center + SampleRadius).ComponentMin(F18ReentryBounds.Max);

    TArray<FVector, TInlineAllocator<12>> Candidates;
    for (int32 Index = 0; Index < 12; ++Index)
    {
        const double X = ManeuverRandom.FRandRange(Min.X, Max.X);
        const double Y = ManeuverRandom.FRandRange(Min.Y, Max.Y);
        const double Z = ManeuverRandom.FRandRange(Min.Z, Max.Z);
        Candidates.Add(F18ReentryTransform.TransformPosition(FVector(X, Y, Z)));
    }
    Candidates.Sort([this](const FVector& A, const FVector& B)
        {
            return FVector::DistSquared(Flight.PositionCm, A) < FVector::DistSquared(Flight.PositionCm, B);
        });

    const double MinimumSeparation = GetJetReentryDistanceCm();
    const double MinimumLeg = FMath::Max(12000.0, Flight.VelocityMps.Size2D() * 150.0);
    for (FVector Point : Candidates)
    {
        if (!PrepareAirLeg(Flight.PositionCm, Point)) continue;
        const FVector LocalPoint = F18ReentryTransform.InverseTransformPosition(Point);
        if (!F18ReentryBounds.IsInsideOrOn(LocalPoint)
            || !ClampToPatrolZone(Point, 0.85).Equals(Point, 1.0)
            || FVector::Dist2D(Point, LastLaunchTarget) < MinimumSeparation
            || FVector::Dist2D(Point, Flight.PositionCm) < MinimumLeg) continue;

        if (SetCombatWaypoint(Point, true))
        {
            EgressWaypoint = TacticalWaypoint;
            EgressBestDistanceCm = FVector::Dist2D(Flight.PositionCm, TacticalWaypoint);
            LastEgressProgressTime = GetWorld()->GetTimeSeconds();
            if (bShowFlightRoute)
                UE_LOG(LogTemp, Log, TEXT("%s: Reentry point selected at %s."),
                    *GetName(), *TacticalWaypoint.ToCompactString());
            return true;
        }
    }
    return false;
}


// Choose a safe departure waypoint using heading, threat, and patrol constraints.
bool AAutonomousAircraft::PlanAttackEgress()
{
    const double Now = GetWorld()->GetTimeSeconds();
    if (Now < NextEgressPlanTime) return false;

    NextEgressPlanTime = Now + 1.0;
    EgressWaypoint.Reset();

    FVector EgressReference = LastLaunchTarget;
    if (!bRepositioningForAttack && SortieProfile == EAircraftSortieProfile::Typhoon)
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
    const bool bF18 = SortieProfile == EAircraftSortieProfile::F18;
    const bool bDrone = SortieProfile == EAircraftSortieProfile::Drone;
    const bool bJet = bF18 || SortieProfile == EAircraftSortieProfile::Typhoon;
    const bool bExtendAway = bWaitingForJetSeparation && (bRepositioningForAttack || Now >= NextAttackTime);
    const FVector TurnReference = bExtendAway ? Away : (bF18 || bDrone || bRepositioningForAttack ? Heading : Away);
    const double TurnAngle = bExtendAway || bRepositioningForAttack ? 35.0 : (bJet ? 90.0 : 30.0);
    // A nearby point behind the drone can sit inside its turn circle.
    const double DroneTurnRadiusCm = bDrone
        ? Flight.VelocityMps.Size2D() * 100.0 / FMath::DegreesToRadians(GetFlightSettings(true).CourseTurnRateDegrees) : 0.0;
    const double SampleDistance = Flight.VelocityMps.Size() * ManeuverRandom.FRandRange(450.0, 700.0);
    const double Distance = bDrone ? FMath::Max(SampleDistance, DroneTurnRadiusCm * 2.0) : SampleDistance;
    const double TurnVariation = ManeuverRandom.FRandRange(-12.0, 12.0);
    const FVector Left = TurnReference.RotateAngleAxis(-(TurnAngle + TurnVariation), FVector::UpVector);
    const FVector Right = TurnReference.RotateAngleAxis(TurnAngle + TurnVariation, FVector::UpVector);
    const FVector SidePreference = bF18 || bDrone || bRepositioningForAttack ? Away : Heading;
    const bool bTryLeftFirst = FVector::DotProduct(SidePreference, Left) >= FVector::DotProduct(SidePreference, Right);
    const FVector Directions[] = { bTryLeftFirst ? Left : Right, bTryLeftFirst ? Right : Left, bExtendAway ? Away : Heading };
    const int32 DirectionCount = bExtendAway || bDrone || bRepositioningForAttack ? UE_ARRAY_COUNT(Directions) : 2;

    constexpr double LegScales[] = { 1.0, 0.7, 0.45 };
    const int32 LegCount = bJet || bDrone ? UE_ARRAY_COUNT(LegScales) : 1;
    const double MinDistance = Flight.VelocityMps.Size() * (bJet ? 120.0 : 250.0);
    const double MaxStraightAlignment = FMath::Cos(FMath::DegreesToRadians(35.0));
    for (int32 Leg = 0; Leg < LegCount; ++Leg)
    {
        for (int32 Index = 0; Index < DirectionCount; ++Index)
        {
            const FVector& Direction = Directions[Index];
            FVector Waypoint = Flight.PositionCm + Direction * (Distance * LegScales[Leg]);
            if (bMissionConfigured) Waypoint = ClampToPatrolZone(Waypoint, 0.8);
            if (FVector::Dist2D(Flight.PositionCm, Waypoint) < MinDistance) continue;
            if (bExtendAway && FVector::DistSquared2D(Waypoint, LastLaunchTarget)
                <= FVector::DistSquared2D(Flight.PositionCm, LastLaunchTarget)) continue;
            if (StalledEgressWaypoint.IsSet()
                && FVector::DistSquared2D(Waypoint, StalledEgressWaypoint.GetValue()) < FMath::Square(10000.0)) continue;
            const FVector ActualDirection = (Waypoint - Flight.PositionCm).GetSafeNormal2D();
            if (bDrone)
            {
                const double Side = FMath::Abs(FVector::CrossProduct(Heading, ActualDirection).Z);
                const double Alignment = FVector::DotProduct(Heading, ActualDirection);
                const double MinimumTurnDistance = DroneTurnRadiusCm * FMath::Max(2.0 * Side, Alignment < 0.0 ? 1.0 : 0.0);
                if (FVector::Dist2D(Flight.PositionCm, Waypoint) < MinimumTurnDistance) continue;
            }
            if (bJet && !bExtendAway && !bRepositioningForAttack
                && FVector::DotProduct(Heading, ActualDirection) > MaxStraightAlignment) continue;

            const double Ground = GroundHeightAt(Waypoint);
            Waypoint.Z = Ground > -100000000.0 ? Ground + MinimumGroundClearanceCm + 1500.0 : Flight.PositionCm.Z;
            if (SortieProfile == EAircraftSortieProfile::Typhoon)
                Waypoint.Z = FMath::Max(Waypoint.Z, Flight.PositionCm.Z);
            if (bMissionConfigured) Waypoint = ClampToPatrolZone(Waypoint, 0.8);
            if (bRepositioningForAttack)
            {
                Waypoint.Z = FMath::Max3(Waypoint.Z, Flight.PositionCm.Z, SafeAltitudeCm);
            }
            if (bF18 && !bRepositioningForAttack)
            {
                constexpr double VerticalStepCm = 12000.0;
                constexpr double MinimumVerticalStepCm = 1500.0;
                const double CurrentAltitude = Flight.PositionCm.Z;
                FVector ClimbWaypoint(Waypoint.X, Waypoint.Y, CurrentAltitude + VerticalStepCm);
                FVector DiveWaypoint(Waypoint.X, Waypoint.Y, CurrentAltitude - VerticalStepCm);
                if (bMissionConfigured)
                {
                    ClimbWaypoint = ClampToPatrolZone(ClimbWaypoint, 0.8);
                    DiveWaypoint = ClampToPatrolZone(DiveWaypoint, 0.8);
                }

                // Preserve terrain clearance at the waypoint and along the current heading.
                DiveWaypoint.Z = FMath::Max(DiveWaypoint.Z, FMath::Max(Waypoint.Z, SafeAltitudeCm + 1500.0));
                if ((ClimbWaypoint.Z >= CurrentAltitude + MinimumVerticalStepCm && SetCombatWaypoint(ClimbWaypoint, true))
                    || (DiveWaypoint.Z <= CurrentAltitude - MinimumVerticalStepCm && SetCombatWaypoint(DiveWaypoint, true)))
                {
                    EgressWaypoint = TacticalWaypoint;
                    EgressBestDistanceCm = FVector::Dist2D(Flight.PositionCm, TacticalWaypoint);
                    LastEgressProgressTime = Now;
                    return true;
                }
            }
            if (SetCombatWaypoint(Waypoint, true))
            {
                EgressWaypoint = TacticalWaypoint;
                EgressBestDistanceCm = FVector::Dist2D(Flight.PositionCm, TacticalWaypoint);
                LastEgressProgressTime = Now;
                return true;
            }
        }
    }
    if (bMissionConfigured)
    {
        // If every normal egress leg was rejected, recover inward first.
        // Jet separation is still checked before the next attack.
        FVector Recovery = bAvoidingBoundary ? BoundaryWaypoint : PatrolTransform.GetLocation();
        if (!bAvoidingBoundary) Recovery.Z = Flight.PositionCm.Z;
        if (FVector::DistSquared2D(Flight.PositionCm, Recovery) >= FMath::Square(MinDistance)
            && (!StalledEgressWaypoint.IsSet()
                || FVector::DistSquared2D(Recovery, StalledEgressWaypoint.GetValue()) >= FMath::Square(10000.0))
            && SetCombatWaypoint(Recovery, true))
        {
            EgressWaypoint = TacticalWaypoint;
            EgressBestDistanceCm = FVector::Dist2D(Flight.PositionCm, TacticalWaypoint);
            LastEgressProgressTime = Now;
            return true;
        }
    }
    if (bJet && bShowFlightRoute)
        UE_LOG(LogTemp, Log, TEXT("%s: no safe combat egress waypoint for this turn."), *GetName());
    return false;
}


// Clear the temporary combat command and active attack target.
void AAutonomousAircraft::ResumePatrol()
{
    if (HasAuthority())
    {
        TacticalCommandExpires = 0.0;
        TacticalAttackTarget.Reset();
        bAttackRunActive = false;
    }
}

