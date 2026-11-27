#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "AircraftFlightModel.h"
#include "AutonomousAircraft.generated.h"

class UBoxComponent;
class USceneComponent;
class UStaticMeshComponent;
class UArrowComponent;
class AEnemyAircraftMissile;
class AAircraftWreck;

UENUM(BlueprintType)
enum class EAirPatrolPhase : uint8
{
    Entering,
    Patrolling,
    Returning,
    Finished
};

UENUM(BlueprintType)
enum class EAircraftSortieProfile : uint8
{
    Custom,
    Typhoon,
    F18,
    Drone
};

// Fixed-wing AI with an explicit aerodynamic solver; no NavMesh or AIController required
UCLASS(Blueprintable)
class APEX_BARAGGE_API AAutonomousAircraft : public APawn
{
    GENERATED_BODY()
public:

    // Create the components and set the initial defaults.
    AAutonomousAircraft();

    // Update movement and gameplay state for the current frame.
    virtual void Tick(float DeltaSeconds) override;

    // Expose the solver velocity in Unreal centimeters per second.
    virtual FVector GetVelocity() const override;

    // Handle projectile contact before the flight solver treats it as a world collision.
    virtual void NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp,
        bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Destruction")
    TSubclassOf<AAircraftWreck> AircraftWreckClass;

    // Components.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UBoxComponent> FlightBody;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<USceneComponent> VisualRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UStaticMeshComponent> AircraftStaticMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UArrowComponent> ForwardArrow;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UArrowComponent> MissileLaunchPoint;

    // Flight settings.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Flight")
    FAircraftFlightSettings FlightSettings;

    // Egress settings.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Egress", meta = (ClampMin = "5", ClampMax = "180"))
    double EgressMaxBankDegrees = 70.0;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Egress", meta = (ClampMin = "1"))
    double EgressMaxRollRateDegrees = 110.0;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Egress", meta = (ClampMin = "5", ClampMax = "180"))
    double EgressMaxPitchDegrees = 34.0;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Egress", meta = (ClampMin = "1"))
    double EgressMaxPitchRateDegrees = 42.0;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Egress", meta = (ClampMin = "1"))
    double EgressLookAheadSeconds = 3.0;

    // Combat settings.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "1", ClampMax = "3"))
    double AttackAlignmentTurnGain = 1.8;

    // Requested horizontal course rate in degrees per second. Zero disables the assist
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Flight", meta = (ClampMin = "0", ClampMax = "30"))
    double JetCourseTurnRateDegrees = 20.0;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Flight")
    EAircraftSortieProfile SortieProfile = EAircraftSortieProfile::Custom;

    // Route settings.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Route", meta = (ClampMin = "1000"))
    double MinimumGroundClearanceCm = 20000.0; // Required terrain clearance, measured in Unreal centimeters.

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Route", meta = (ClampMin = "1"))
    double WaypointLookAheadSeconds = 4.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Route", meta = (ClampMin = "10"))
    double EntryTimeoutSeconds = 180.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Route", meta = (ClampMin = "10"))
    double ReturnTimeoutSeconds = 240.0;

    // Debug display.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Debug")
    bool bShowFlightRoute = false;

    // Runtime state.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|State")
    EAirPatrolPhase FlightPhase = EAirPatrolPhase::Entering;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|State")
    TArray<FVector> PlannedRoute;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|State")
    double AirspeedKmh = 0.0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|State")
    double AngleOfAttackDegrees = 0.0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|State")
    double LoadFactor = 0.0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|State")
    bool bStalled = false;

    // Combat settings.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|Combat")
    bool bAttackRunActive = false; // Runtime result of the current attack-guidance checks.

    // Called by the spawner before FinishSpawning. Area uses world cm
    // Local bounds are retained so rotated and scaled level volumes remain usable.
    void ConfigureMission(const FTransform& AreaTransform, const FVector& AreaHalfExtent,
        const FVector& ReturnPoint, double PatrolSeconds, int32 Seed, const UBoxComponent* ExitBox,
        const TArray<FVector>& ApproachPoints, const UBoxComponent* F18ReentryBox = nullptr);

    // Stop tactical guidance and start the mission return route.
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Mission")
    void RequestReturn();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat")
    TSubclassOf<AEnemyAircraftMissile> AttackMissileClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat")
    bool bMissileRequiresLauncher = false;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat")
    FName AttackTargetTag = TEXT("EnemyAirStrikeTarget");

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "1"))
    double TargetSearchRangeMeters = 6000.0; // Maximum distance at which tagged targets are considered.

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "1"))
    double MinLaunchRangeMeters = 700.0; // Configured lower launch-distance limit, in meters.

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "1"))
    double MaxLaunchRangeMeters = 2500.0; // Configured upper launch-distance limit, in meters.

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "0"))
    double MinLaunchAltitudeMeters = 120.0; // Configured minimum firing height above the traced ground.

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "0"))
    double MaxLaunchAltitudeMeters = 850.0; // Configured maximum firing height above the traced ground.

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "1", ClampMax = "89"))
    double LaunchConeHalfAngleDegrees = 40.0; // Allowed target angle around the aircraft forward direction.

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "1", ClampMax = "89"))
    double MaxLaunchElevationDegrees = 75.0; // Maximum permitted vertical angle from the launch point to the target.

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "1"))
    double AttackCooldownSeconds = 12.0; // Waiting time between successful launches.

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "0"))
    int32 MissilesPerSortie = 2; // Initial ammunition setting for a sortie.

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|Combat")
    int32 MissilesRemaining = 0; // Runtime ammunition counter, reduced after each successful launch.

    // Find the nearest eligible actor carrying the configured attack tag.
    // The actor must carry the configured tag and remain inside the search radius.
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Combat")
    AActor* FindAttackTarget() const;

    // Check whether cooldown, separation, or repositioning requires an egress leg.
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Combat")
    bool ShouldExtendAttackRun(AActor* Target) const;

    // Check whether the aircraft can launch at this target.
    // This includes approach alignment, range, terrain height and line of sight.
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Combat")
    bool CanLaunchAttackMissile(AActor* Target) const;

    // Launch a missile and update ammunition and cooldown.
    // A successful spawn consumes one missile and starts the cooldown.
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Combat")
    bool TryLaunchAttackMissile(AActor* Target);

    // Plan an approach that aligns the aircraft with its attack target.
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Combat")
    bool FlyAttackApproach(AActor* Target, double AttackAltitudeMeters = 450.0);

    // Follow or replan an egress leg before another attack attempt.
    // Cooldown and target separation are checked before another attack run.
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Combat")
    bool FlyAttackEgress();

    // Clear the temporary combat command and active attack target.
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Combat")
    void ResumePatrol();

protected:

    // Set up the component or actor when play begins.
    virtual void BeginPlay() override;

    // Clear timers, bindings and temporary state when play ends.
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    FAircraftFlightState Flight;
    FAircraftFlightSettings PatrolFlightSettings;
    FVector BoundaryWaypoint = FVector::ZeroVector;
    double NextBoundaryCheck = 0.0;
    bool bAvoidingBoundary = false;
    bool bHasAttackRecoveryWaypoint = false;
    FVector TacticalWaypoint = FVector::ZeroVector;
    double TacticalCommandExpires = 0.0; // World time after which the current combat waypoint stops being active.
    bool bTacticalEgress = false;
    bool bRepositioningForAttack = false;
    TWeakObjectPtr<AActor> TacticalAttackTarget;
    bool bEgressLegFinished = false;
    double NextAttackTime = 0.0;
    double AttackRepositionUntil = 0.0;
    double ContinueAttackUntil = 0.0;
    double ApproachHeightVariationMeters = 0.0;
    FVector LastLaunchTarget = FVector::ZeroVector;
    bool bWaitingForJetSeparation = false; // Prevents a new approach until enough distance from the target is available.
    TOptional<FVector> EgressWaypoint;
    TOptional<FVector> StalledEgressWaypoint;
    double EgressBestDistanceCm = 0.0;
    double LastEgressProgressTime = 0.0;
    double NextEgressPlanTime = 0.0;
    FRandomStream ManeuverRandom;

    // Apply the selected aircraft profile.
    void ApplySortieProfile();
    FTransform F18ReentryTransform = FTransform::Identity;
    FBox F18ReentryBounds = FBox(ForceInit);
    bool bTryF18ReentryZone = false;
    bool bFollowingF18ReentryPoint = false;

    // Sample a usable point in the assigned F18 reentry volume.
    // Candidate points stay inside the assigned volume and must have a clear flight leg.
    bool PlanF18ReentryPoint();

    // Choose a safe departure waypoint using heading, threat, and patrol constraints.
    bool PlanAttackEgress();

    // Check authority, mission phase, missile class, and remaining ammunition.
    bool CanAcceptCombatOrders() const;

    // Compare the aircraft course and nose direction with the target bearing.
    // Both the nose direction and horizontal velocity must point toward the target.
    bool IsAlignedForAttack(const AActor* Target) const;

    // Validate the target actor, attack tag, world, and search distance.
    bool CanAttackTarget(const AActor* Target) const;

    // Validate and activate a temporary combat waypoint.
    // The command expires unless the AI refreshes it.
    bool SetCombatWaypoint(FVector Waypoint, bool bEgress = false, bool bAligning = false,
        AActor* AttackTarget = nullptr, const TCHAR** OutRejection = nullptr);

    // Resolve the minimum launch distance for the current profile.
    double GetAttackMinRangeMeters() const;

    // Check whether the target is too close for the current launch rules.
    bool IsInsideAttackMinRange(const AActor* Target) const;

    // Compute the target separation required before another attack run.
    double GetJetReentryDistanceCm() const;

    // Resolve the launch arrow position or a safe nose-offset fallback.
    FVector GetMissileLaunchPosition() const;

    // Record the launch decision and emit throttled diagnostic output.
    bool ReportLaunchCheck(const TCHAR* Blocker, const AActor* Target) const;
    mutable FName LastLaunchCheckStatus = NAME_None;
    mutable FName LastLoggedLaunchCheckStatus = NAME_None;
    mutable double NextLaunchCheckLogTime = 0.0;
    mutable double DebugLastLaunchCheckTime = 0.0;
    mutable FString DebugTargetSearch;
    mutable double DebugLastTargetSearchTime = 0.0;
    TWeakObjectPtr<AActor> DebugApproachTarget;
    FName DebugApproachStatus = NAME_None;
    double DebugLastApproachTime = 0.0;
    double NextAttackDebugTime = 0.0;

    // Report the result of planning an attack approach.
    bool RecordAttackApproach(bool bAccepted, const TCHAR* Status);

    // Draw the current launch limits and flight diagnostics.
    void DrawAttackDebug(double Now, double Gravity, const FAircraftFlightSettings& Settings,
        const FVector& FlightGoal, bool bUseTacticalWaypoint);
    FTransform PatrolTransform;
    FVector PatrolHalfExtent = FVector(250000.0, 250000.0, 20000.0);

    // Build a turn and final approach through the configured exit markers.
    // Turning arcs are tested before joining the final exit approach.
    void PlanExitRoute();

    // Advance along the planned exit path and select its target speed.
    FVector FollowExitRoute();
    TArray<double> ReturnSegmentSpeeds;
    int32 ReturnSegment = 0;
    double ReturnReplanTime = 0.0;
    int32 ReturnProgressSegment = 0;
    double ReturnProgressAlong = 0.0;
    double ReturnTargetSpeed = 0.0;
    FVector DespawnPosition = FVector::ZeroVector;
    FTransform ExitVolumeTransform;
    FBox ExitLocalBounds = FBox(ForceInit);
    TArray<FVector> ExitApproachPoints;
    FRandomStream RouteRandom;
    double PatrolDuration = 120.0;
    double PhaseStartedAt = 0.0;
    double NextTerrainCheck = 0.0;
    double SafeAltitudeCm = -100000000.0; // Terrain-derived world altitude floor used by the flight solver.
    double Accumulator = 0.0;
    bool bMissionConfigured = false;
    bool bFinishingEntryLeg = false;
    bool bUsesTightPatrolLimits = false;

    // Find a reachable entry point inside the patrol area.
    bool FindEntryPoint(FVector& OutPoint) const;

    // Restrict a world position to a fraction of the oriented patrol box.
    FVector ClampToPatrolZone(const FVector& Point, double ExtentFraction) const;

    // Measure the smallest signed distance to the patrol box faces.
    double PatrolClearance(const FVector& Point) const;

    // Simulate a candidate leg and measure its predicted patrol clearance.
    double PredictPatrolClearance(const FVector& Goal, double Horizon, double Gravity,
        const FAircraftFlightSettings& Settings, FAircraftFlightState* InOutPrediction = nullptr) const;

    // Choose recovery guidance before the aircraft leaves patrol bounds.
    // Predicted motion is used to select an inward recovery turn.
    void UpdateBoundaryGuidance(const FVector& Goal, double Now, double Gravity,
        const FAircraftFlightSettings& Settings, bool bHasAttackLeg);

    // Select flight settings for patrol, combat, or the return approach.
    // Patrol, attack alignment and exit guidance can use different tuning.
    FAircraftFlightSettings GetFlightSettings(bool bEgress, bool bAligning = false) const;

    // Sample and score reachable patrol waypoints.
    bool ChoosePatrolPoint(FVector& OutPoint);

    // Validate terrain clearance, climb angle, and obstacles along a flight leg.
    // Steep climbs and intersections with static geometry are rejected.
    bool PrepareAirLeg(const FVector& From, FVector& Goal) const;

    // Trace world-static geometry to find the ground height at a location.
    // Only world-static geometry is traced; a sentinel value indicates a missed trace.
    double GroundHeightAt(const FVector& Location) const;

    // Advance entry, patrol, and return mission phases.
    void UpdateMission(double Now);

    // Update the terrain altitude floor along the current flight direction.
    void RefreshTerrainClearance();

    // Finish mission state and destroy the aircraft actor.
    void CompleteMission();
};
