#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AllyConvoyCoordinator.generated.h"

class APawn;
class AController;

/**
 * Saved control settings and route progress for one convoy vehicle.
 */
struct FAllyConvoyMemberState
{
    TWeakObjectPtr<APawn> Vehicle;
    TWeakObjectPtr<AController> Controller;
    TArray<FVector> Path;
    int32 PathIndex = 1;
    int32 RouteSegment = 0;
    double Progress = 0.0;
    double OriginalMaxSpeed = 0.0; // Saved before convoy takeover and restored when control is released.
    double NextRepathTime = 0.0; // Earliest world time when another navigation update should be attempted.
    double PathHeight = 0.0;
    bool bSavedControllerTick = false;
    bool bPausedBrain = false;
    bool bControlled = false;
    bool bReportedControlFailure = false;
};

/**
 * Keeps convoy vehicles moving along a shared route.
 */
UCLASS(Blueprintable)
class APEX_BARAGGE_API AAllyConvoyCoordinator : public AActor
{
    GENERATED_BODY()

public:

    // Create the components and set the initial defaults.
    AAllyConvoyCoordinator();

    // Ordered level instances: element 0 leads, element 1 follows it, etc.
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Convoy")
    TArray<TObjectPtr<APawn>> Vehicles;

    // Empty = copy RoutePoints from the first living vehicle's existing AI controller.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Route")
    TArray<FVector> RoutePoints;

    // Convoy spacing.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Spacing", meta = (ClampMin = "100.0"))
    double CenterSpacing = 1000.0; // Desired center-to-center spacing between convoy vehicles.

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Spacing", meta = (ClampMin = "10.0"))
    double StopBuffer = 100.0; // Extra clearance added to the estimated braking distance.

    // Driving.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Driving", meta = (ClampMin = "50.0"))
    double LookAhead = 1200.0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Driving", meta = (ClampMin = "1.0"))
    double BrakeDeceleration = 200.0; // Deceleration estimate used to convert speed into stopping distance.

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Driving", meta = (ClampMin = "1.0", ClampMax = "90.0"))
    double TurnInPlaceAngle = 35.0;

    // Navigation.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Navigation", meta = (ClampMin = "0.1"))
    double RepathInterval = 0.5;

    // Debug display.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Debug")
    bool bShowDebug = false;

    // Runtime state.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Convoy|State")
    bool bRouteReady = false;

    // Replace the convoy route and reset its prepared navigation state.
    UFUNCTION(BlueprintCallable, Category = "Convoy")
    void SetConvoyRoute(const TArray<FVector>& Points);

    // Find the living convoy vehicle immediately ahead.
    UFUNCTION(BlueprintPure, Category = "Convoy")
    APawn* GetPrecedingVehicle(APawn* Vehicle) const;

    // Update movement and gameplay state for the current frame.
    virtual void Tick(float DeltaSeconds) override;

protected:

    // Set up the component or actor when play begins.
    virtual void BeginPlay() override;

    // Clear timers, bindings and temporary state when play ends.
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
    TArray<FAllyConvoyMemberState> Members;
    TArray<double> RouteDistances;
    double NextBootstrapTime = 0.0;
    bool bReportedMissingRoute = false;

    // Read, clean, and measure the shared convoy route.
    bool PrepareRoute();

    // Pause the vehicle controller and hand driving commands to the convoy.
    // The original controller tick and speed limit are saved for later restoration.
    bool TakeControl(FAllyConvoyMemberState& Member);

    // Restore the original controller, speed limit, and driving ownership.
    // Previously saved controller and driving settings are restored.
    void ReleaseControl(FAllyConvoyMemberState& Member);

    // Project a convoy member onto the route and update its progress.
    // After initialization, projected route progress is prevented from moving backward.
    void UpdateProgress(FAllyConvoyMemberState& Member, bool bInitial);

    // Interpolate the world position at a requested route distance.
    FVector RoutePosition(double Distance) const;

    // Find a complete navigation path that respects the convoy stop line.
    bool BuildPath(FAllyConvoyMemberState& Member, double GoalProgress, double MaximumProgress);

    // Compute braking, steering, and speed commands for a convoy member.
    // Spacing, navigation and obstacle checks are combined before sending drive commands.
    void DriveMember(FAllyConvoyMemberState& Member, const FAllyConvoyMemberState* Front, double Now);
};
