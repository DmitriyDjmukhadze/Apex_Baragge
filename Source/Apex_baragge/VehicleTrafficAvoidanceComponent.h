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

USTRUCT(BlueprintType)
struct APEX_BARAGGE_API FVehicleTrafficDecision
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Traffic")
    bool bOverrideDrive = false;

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
    UVehicleTrafficAvoidanceComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Timing", meta = (ClampMin = "0.0"))
    double WaitBeforeDetour = 2.0;

    // Seconds of travel scanned ahead. No drive override while only preparing
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Prediction", meta = (ClampMin = "2.0"))
    double PlanAheadSeconds = 4.0;

    // Commit to the prepared bypass when this time to contact remains
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Prediction", meta = (ClampMin = "0.5"))
    double BeginDetourSeconds = 2.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Prediction", meta = (ClampMin = "0.25"))
    double PlanRefreshInterval = 0.5;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Prediction", meta = (ClampMin = "500.0"))
    double MaxPredictionDistance = 6000.0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Traffic|Debug")
    double TimeToObstacle = -1.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Timing", meta = (ClampMin = "0.25"))
    double RetryInterval = 1.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Geometry", meta = (ClampMin = "100.0"))
    double LookAheadDistance = 500.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Geometry", meta = (ClampMin = "0.0"))
    double BodyClearance = 25.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Planning", meta = (ClampMin = "1", ClampMax = "64"))
    int32 RejoinSearchAhead = 32;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Planning", meta = (ClampMin = "100.0"))
    double MaxDetourLength = 6000.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Planning", meta = (ClampMin = "0.0"))
    double PreferRightSideCost = 100.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Driving", meta = (ClampMin = "20.0"))
    double WaypointRadius = 60.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Driving", meta = (ClampMin = "1.0", ClampMax = "90.0"))
    double TurnInPlaceAngle = 35.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Driving", meta = (ClampMin = "1.0", ClampMax = "180.0"))
    double FullSteerAngle = 45.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traffic|Debug")
    bool bShowAvoidancePath = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Traffic|Debug")
    EVehicleTrafficState State = EVehicleTrafficState::Clear;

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

    UFUNCTION(BlueprintCallable, Category = "AI|Traffic")
    void ResetAvoidance();

protected:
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
    double PreparedAt = -1.0;
    double NextPreparationTime = 0.0;
    FVector PreparedBlockerPosition = FVector::ZeroVector;
    FVector PreviousVehiclePosition = FVector::ZeroVector;
    double PreviousSampleTime = -1.0;

    bool ProbeFuture(AActor* Vehicle, const TArray<FVector>& RoutePoints,
        int32 RouteTargetIndex, const TArray<FVector>& NavigationPoints,
        int32 NavigationPointIndex, double Distance, FHitResult& Hit,
        double& DistanceToHit, FVector& HitDirection) const;
    bool ActivatePreparedDetour(AActor* Vehicle, AActor* Blocker,
        int32 RouteTargetIndex, double Now);
    FVehicleTrafficDecision DriveDetour(AActor* Vehicle) const;

    bool Probe(AActor* Vehicle, const FVector& Goal, FHitResult& Hit) const;
    bool ShouldYieldTo(AActor* Vehicle, AActor* Blocker) const;
    bool BuildDetour(AActor* Vehicle, AActor* Blocker,
        const TArray<FVector>& RoutePoints, int32 RouteTargetIndex,
        const FVector& Forward, double RollingSpeed = 0.0);
    void RecordBlockage(AActor* Blocker, double Now);
    void DrawDetour() const;
};
