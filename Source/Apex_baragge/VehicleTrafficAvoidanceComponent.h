#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VehicleTrafficAvoidanceComponent.generated.h"

UENUM(BlueprintType)
enum class EVehicleTrafficState : uint8
{
    Clear,
    Waiting,
    Yielding,
    Detouring,
    NoSpace,
    Preparing
};

/**
 * Driving commands returned by traffic avoidance.
 */
USTRUCT(BlueprintType)
struct APEX_BARAGGE_API FVehicleTrafficDecision
{
    GENERATED_BODY()

    // Traffic.
    UPROPERTY(BlueprintReadOnly, Category = "Traffic")
    bool bOverrideDrive = false; // When true, use this decision instead of the controller drive command.

    UPROPERTY(BlueprintReadOnly, Category = "Traffic")
    double DriveDirection = 0.0;

    UPROPERTY(BlueprintReadOnly, Category = "Traffic")
    double Steer = 0.0;

    UPROPERTY(BlueprintReadOnly, Category = "Traffic")
    bool bBrake = true;

    UPROPERTY(BlueprintReadOnly, Category = "Traffic")
    bool bAdvanceRoute = false;

    UPROPERTY(BlueprintReadOnly, Category = "Traffic")
    int32 NextRouteTargetIndex = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Traffic")
    EVehicleTrafficState State = EVehicleTrafficState::Clear;
};

// Local traffic manoeuvres, called explicitly by the existing AI controller Tick
UCLASS(ClassGroup = (AI), meta = (BlueprintSpawnableComponent,
    DisplayName = "Vehicle Traffic Avoidance"))
    class APEX_BARAGGE_API UVehicleTrafficAvoidanceComponent : public UActorComponent
{
    GENERATED_BODY()

public:

    // Create the components and set the initial defaults.
    UVehicleTrafficAvoidanceComponent();

    // Timing.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Timing", meta = (ClampMin = "0.0"))
    double WaitBeforeDetour = 2.0;

    // Seconds of travel scanned ahead. No drive override while only preparing
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Prediction", meta = (ClampMin = "2.0"))
    double PlanAheadSeconds = 4.0; // Travel time scanned ahead to detect traffic before contact.

    // Commit to the prepared bypass when this time to contact remains
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Prediction", meta = (ClampMin = "0.5"))
    double BeginDetourSeconds = 2.0; // Predicted contact time at which a prepared bypass becomes active.

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Prediction", meta = (ClampMin = "0.25"))
    double PlanRefreshInterval = 0.5;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Prediction", meta = (ClampMin = "500.0"))
    double MaxPredictionDistance = 6000.0;

    // Debug display.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Traffic|Debug")
    double TimeToObstacle = -1.0;

    // Timing.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Timing", meta = (ClampMin = "0.25"))
    double RetryInterval = 1.0;

    // Collision clearance.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Geometry", meta = (ClampMin = "100.0"))
    double LookAheadDistance = 500.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Geometry", meta = (ClampMin = "0.0"))
    double BodyClearance = 25.0;

    // Detour planning.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Planning", meta = (ClampMin = "1", ClampMax = "64"))
    int32 RejoinSearchAhead = 32; // Number of upcoming route points considered for rejoining.

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Planning", meta = (ClampMin = "100.0"))
    double MaxDetourLength = 6000.0; // Reject bypasses longer than this limit.

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Planning", meta = (ClampMin = "0.0"))
    double PreferRightSideCost = 100.0;

    // Driving.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Driving", meta = (ClampMin = "20.0"))
    double WaypointRadius = 60.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Driving", meta = (ClampMin = "1.0", ClampMax = "90.0"))
    double TurnInPlaceAngle = 35.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Driving", meta = (ClampMin = "1.0", ClampMax = "180.0"))
    double FullSteerAngle = 45.0;

    // Debug display.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Debug")
    bool bShowAvoidancePath = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Traffic|Debug")
    EVehicleTrafficState State = EVehicleTrafficState::Clear;

    // Return a driving decision for the current traffic situation.
    // A bypass may be prepared in advance, then committed as a driving override.
    UFUNCTION(BlueprintCallable, Category = "AI|Traffic",
        meta = (AutoCreateRefTerm = "RoutePoints,NavigationPoints"))
    FVehicleTrafficDecision UpdateTrafficAvoidance(
        AActor* Vehicle,
        const TArray<FVector>& RoutePoints,
        int32 RouteTargetIndex,
        const TArray<FVector>& NavigationPoints,
        int32 NavigationPointIndex,
        bool bFollowingRoute,
        bool bHasNavigationPath);

    // Clear observed traffic, detour geometry, timing, and avoidance state.
    UFUNCTION(BlueprintCallable, Category = "AI|Traffic")
    void ResetAvoidance();

protected:

    // Clear timers, bindings and temporary state when play ends.
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    UPROPERTY(Transient)
    TWeakObjectPtr<AActor> ObservedVehicle;

    UPROPERTY(Transient)
    TWeakObjectPtr<AActor> BlockingActor;

    UPROPERTY(Transient)
    TArray<FVector> DetourPoints;

    int32 DetourPointIndex = 0;
    int32 RejoinRouteIndex = INDEX_NONE;
    double BlockedSince = -1.0;
    double NextAttemptTime = 0.0;
    double DetourHeightOffset = 60.0;
    bool bDetourActive = false;
    bool bPreparedDetour = false;
    bool bRollingDetour = false;
    double PreparedAt = -1.0; // Timestamp used to reject stale bypass plans.
    double NextPreparationTime = 0.0;
    FVector PreparedBlockerPosition = FVector::ZeroVector;
    FVector PreviousVehiclePosition = FVector::ZeroVector;
    double PreviousSampleTime = -1.0;

    // Sweep upcoming route segments to predict an obstruction before contact.
    bool ProbeFuture(AActor* Vehicle, const TArray<FVector>& RoutePoints,
        int32 RouteTargetIndex, const TArray<FVector>& NavigationPoints,
        int32 NavigationPointIndex, double Distance, FHitResult& Hit,
        double& DistanceToHit, FVector& HitDirection) const;

    // Validate and commit a previously prepared bypass route.
    bool ActivatePreparedDetour(AActor* Vehicle, AActor* Blocker,
        int32 RouteTargetIndex, double Now);

    // Produce steering and drive commands for the active detour waypoint.
    FVehicleTrafficDecision DriveDetour(AActor* Vehicle) const;

    // Sweep ahead of the vehicle to find its immediate obstruction.
    bool Probe(AActor* Vehicle, const FVector& Goal, FHitResult& Hit) const;

    // Decide which vehicle should wait based on movement and traffic priority.
    bool ShouldYieldTo(AActor* Vehicle, AActor* Blocker) const;

    // Generate and score navigation bypasses around the blocking actor.
    // Candidates must satisfy hull clearance, path length and route-rejoin checks.
    bool BuildDetour(AActor* Vehicle, AActor* Blocker,
        const TArray<FVector>& RoutePoints, int32 RouteTargetIndex,
        const FVector& Forward, double RollingSpeed = 0.0);

    // Track the blocking actor and start the waiting interval.
    void RecordBlockage(AActor* Blocker, double Now);

    // Render the prepared or active traffic avoidance path.
    void DrawDetour() const;
};
