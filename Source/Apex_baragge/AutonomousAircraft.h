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
    AAutonomousAircraft();
    virtual void Tick(float DeltaSeconds) override;
    virtual FVector GetVelocity() const override;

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

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Flight")
    FAircraftFlightSettings FlightSettings;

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

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "1", ClampMax = "3"))
    double AttackAlignmentTurnGain = 1.8;

    // Requested horizontal course rate in degrees per second. Zero disables the assist
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Flight", meta = (ClampMin = "0", ClampMax = "30"))
    double JetCourseTurnRateDegrees = 20.0;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Flight")
    EAircraftSortieProfile SortieProfile = EAircraftSortieProfile::Custom;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Route", meta = (ClampMin = "1000"))
    double MinimumGroundClearanceCm = 20000.0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Route", meta = (ClampMin = "1"))
    double WaypointLookAheadSeconds = 4.0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Route", meta = (ClampMin = "10"))
    double EntryTimeoutSeconds = 180.0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Route", meta = (ClampMin = "10"))
    double ReturnTimeoutSeconds = 240.0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Debug")
    bool bShowFlightRoute = false;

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
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|Combat")
    bool bAttackRunActive = false;

    // Called by the spawner before FinishSpawning. Area uses world cm
    void ConfigureMission(const FTransform& AreaTransform, const FVector& AreaHalfExtent,
        const FVector& ReturnPoint, double PatrolSeconds, int32 Seed, const UBoxComponent* ExitBox,
        const TArray<FVector>& ApproachPoints, const UBoxComponent* F18ReentryBox = nullptr);
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Mission")
    void RequestReturn();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat")
    TSubclassOf<AEnemyAircraftMissile> AttackMissileClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat")
    bool bMissileRequiresLauncher = false;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat")
    FName AttackTargetTag = TEXT("EnemyAirStrikeTarget");
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "1"))
    double TargetSearchRangeMeters = 6000.0;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "1"))
    double MinLaunchRangeMeters = 900.0;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "1"))
    double MaxLaunchRangeMeters = 2500.0;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "0"))
    double MinLaunchAltitudeMeters = 250.0;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "0"))
    double MaxLaunchAltitudeMeters = 850.0;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "1", ClampMax = "89"))
    double LaunchConeHalfAngleDegrees = 40.0;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "1", ClampMax = "89"))
    double MaxLaunchElevationDegrees = 75.0;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "1"))
    double AttackCooldownSeconds = 12.0;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aircraft|Combat", meta = (ClampMin = "0"))
    int32 MissilesPerSortie = 2;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|Combat")
    int32 MissilesRemaining = 0;

    UFUNCTION(BlueprintCallable, Category = "Aircraft|Combat")
    AActor* FindAttackTarget() const;
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Combat")
    bool ShouldExtendAttackRun(AActor* Target) const;
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Combat")
    bool CanLaunchAttackMissile(AActor* Target) const;
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Combat")
    bool TryLaunchAttackMissile(AActor* Target);
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Combat")
    bool FlyAttackApproach(AActor* Target, double AttackAltitudeMeters = 450.0);
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Combat")
    bool FlyAttackEgress();
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Combat")
    void ResumePatrol();

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    FAircraftFlightState Flight;
    FAircraftFlightSettings PatrolFlightSettings;
    FVector BoundaryWaypoint = FVector::ZeroVector;
    double NextBoundaryCheck = 0.0;
    bool bAvoidingBoundary = false;
    bool bHasAttackRecoveryWaypoint = false;
    FVector TacticalWaypoint = FVector::ZeroVector;
    double TacticalCommandExpires = 0.0;
    bool bTacticalEgress = false;
    bool bRepositioningForAttack = false;
    TWeakObjectPtr<AActor> TacticalAttackTarget;
    bool bEgressLegFinished = false;
    double NextAttackTime = 0.0;
    double AttackRepositionUntil = 0.0;
    double ContinueAttackUntil = 0.0;
    double ApproachHeightVariationMeters = 0.0;
    FVector LastLaunchTarget = FVector::ZeroVector;
    bool bWaitingForJetSeparation = false;
    TOptional<FVector> EgressWaypoint;
    TOptional<FVector> StalledEgressWaypoint;
    double EgressBestDistanceCm = 0.0;
    double LastEgressProgressTime = 0.0;
    double NextEgressPlanTime = 0.0;
    FRandomStream ManeuverRandom;

    void ApplySortieProfile();
    FTransform F18ReentryTransform = FTransform::Identity;
    FBox F18ReentryBounds = FBox(ForceInit);
    bool bTryF18ReentryZone = false;
    bool bFollowingF18ReentryPoint = false;

    bool PlanF18ReentryPoint();
    bool PlanAttackEgress();
    bool CanAcceptCombatOrders() const;
    bool IsAlignedForAttack(const AActor* Target) const;
    bool CanAttackTarget(const AActor* Target) const;
    bool SetCombatWaypoint(FVector Waypoint, bool bEgress = false, bool bAligning = false,
        AActor* AttackTarget = nullptr, const TCHAR** OutRejection = nullptr);
    double GetAttackMinRangeMeters() const;
    bool IsInsideAttackMinRange(const AActor* Target) const;
    double GetJetReentryDistanceCm() const;
    FVector GetMissileLaunchPosition() const;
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
    bool RecordAttackApproach(bool bAccepted, const TCHAR* Status);
    void DrawAttackDebug(double Now, double Gravity, const FAircraftFlightSettings& Settings,
        const FVector& FlightGoal, bool bUseTacticalWaypoint);
    FTransform PatrolTransform;
    FVector PatrolHalfExtent = FVector(250000.0, 250000.0, 20000.0);
    void PlanExitRoute();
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
    double SafeAltitudeCm = -100000000.0;
    double Accumulator = 0.0;
    bool bMissionConfigured = false;
    bool bFinishingEntryLeg = false;
    bool bUsesTightPatrolLimits = false;

    bool FindEntryPoint(FVector& OutPoint) const;
    FVector ClampToPatrolZone(const FVector& Point, double ExtentFraction) const;
    double PatrolClearance(const FVector& Point) const;
    double PredictPatrolClearance(const FVector& Goal, double Horizon, double Gravity,
        const FAircraftFlightSettings& Settings, FAircraftFlightState* InOutPrediction = nullptr) const;
    void UpdateBoundaryGuidance(const FVector& Goal, double Now, double Gravity,
        const FAircraftFlightSettings& Settings, bool bHasAttackLeg);
    FAircraftFlightSettings GetFlightSettings(bool bEgress, bool bAligning = false) const;
    bool ChoosePatrolPoint(FVector& OutPoint);
    bool PrepareAirLeg(const FVector& From, FVector& Goal) const;
    double GroundHeightAt(const FVector& Location) const;
    void UpdateMission(double Now);
    void RefreshTerrainClearance();
    void CompleteMission();
};
