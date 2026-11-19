#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AllyConvoyCoordinator.generated.h"

class APawn;
class AController;

struct FAllyConvoyMemberState
{
    TWeakObjectPtr<APawn> Vehicle;
    TWeakObjectPtr<AController> Controller;
    TArray<FVector> Path;
    int32 PathIndex = 1;
    int32 RouteSegment = 0;
    double Progress = 0.0;
    double OriginalMaxSpeed = 0.0;
    double NextRepathTime = 0.0;
    double PathHeight = 0.0;
    bool bSavedControllerTick = false;
    bool bPausedBrain = false;
    bool bControlled = false;
    bool bReportedControlFailure = false;
};

UCLASS(Blueprintable)
class APEX_BARAGGE_API AAllyConvoyCoordinator : public AActor
{
    GENERATED_BODY()

public:
    AAllyConvoyCoordinator();

    // Ordered level instances: element 0 leads, element 1 follows it, etc.
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Convoy")
    TArray<TObjectPtr<APawn>> Vehicles;

    // Empty = copy RoutePoints from the first living vehicle's existing AI controller.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Route")
    TArray<FVector> RoutePoints;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Spacing", meta = (ClampMin = "100.0"))
    double CenterSpacing = 1000.0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Spacing", meta = (ClampMin = "10.0"))
    double StopBuffer = 100.0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Driving", meta = (ClampMin = "50.0"))
    double LookAhead = 1200.0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Driving", meta = (ClampMin = "1.0"))
    double BrakeDeceleration = 200.0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Driving", meta = (ClampMin = "1.0", ClampMax = "90.0"))
    double TurnInPlaceAngle = 35.0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Navigation", meta = (ClampMin = "0.1"))
    double RepathInterval = 0.5;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Convoy|Debug")
    bool bShowDebug = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Convoy|State")
    bool bRouteReady = false;

    UFUNCTION(BlueprintCallable, Category = "Convoy")
    void SetConvoyRoute(const TArray<FVector>& Points);

    UFUNCTION(BlueprintPure, Category = "Convoy")
    APawn* GetPrecedingVehicle(APawn* Vehicle) const;

    virtual void Tick(float DeltaSeconds) override;

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
    TArray<FAllyConvoyMemberState> Members;
    TArray<double> RouteDistances;
    double NextBootstrapTime = 0.0;
    bool bReportedMissingRoute = false;

    bool PrepareRoute();
    bool TakeControl(FAllyConvoyMemberState& Member);
    void ReleaseControl(FAllyConvoyMemberState& Member);
    void UpdateProgress(FAllyConvoyMemberState& Member, bool bInitial);
    FVector RoutePosition(double Distance) const;
    bool BuildPath(FAllyConvoyMemberState& Member, double GoalProgress, double MaximumProgress);
    void DriveMember(FAllyConvoyMemberState& Member, const FAllyConvoyMemberState* Front, double Now);
};
