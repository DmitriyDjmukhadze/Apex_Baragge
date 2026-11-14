#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AircraftPatrolSpawner.generated.h"

class AAutonomousAircraft;
class ATriggerBox;
class USceneComponent;
class UArrowComponent;

/** One live aircraft per spawner; destruction/return starts a cooldown timer. */
UCLASS(Blueprintable)
class APEX_BARAGGE_API AAircraftPatrolSpawner : public AActor
{
    GENERATED_BODY()
public:
    AAircraftPatrolSpawner();
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<USceneComponent> SceneRoot;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UArrowComponent> SpawnPoint;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UArrowComponent> DespawnPoint;

    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Aircraft|Level Markers")
    TObjectPtr<AActor> SpawnMarker;
    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Aircraft|Level Markers")
    TObjectPtr<AActor> DespawnMarker;
    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Aircraft|Level Markers",
        meta = (ToolTip = "Ordered Target Points for the return flight. Place the last one on the straight approach to the exit box."))
    TArray<TObjectPtr<AActor>> ExitApproachMarkers;
    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Aircraft|Level Markers")
    TObjectPtr<ATriggerBox> PatrolZone;

    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Aircraft|Level Markers")
    TObjectPtr<ATriggerBox> F18ReentryZone;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Spawn")
    TSubclassOf<AAutonomousAircraft> AircraftClass;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Spawn")
    bool bAutoStart = true;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Spawn", meta = (ClampMin = "0"))
    double InitialDelaySeconds = 2.0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Spawn", meta = (ClampMin = "1"))
    double RespawnDelaySeconds = 30.0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Spawn", meta = (ClampMin = "1"))
    double FailedSpawnRetrySeconds = 5.0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Mission", meta = (ClampMin = "1"))
    double PatrolDurationSeconds = 120.0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Mission")
    int32 RandomSeed = 12345;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Debug")
    bool bShowFlightRoutes = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|State")
    TObjectPtr<AAutonomousAircraft> ActiveAircraft;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|State")
    int32 TotalSpawned = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|State")
    bool bCycleRunning = false;

    UFUNCTION(BlueprintCallable, Category = "Aircraft|Spawn")
    void StartCycle();
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Spawn")
    void StopCycle(bool bRemoveCurrentAircraft = true);
protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
private:
    FTimerHandle SpawnTimer;
    void ScheduleSpawn(double Delay);
    void SpawnAircraft();
    UFUNCTION()
    void OnAircraftDestroyed(AActor* DestroyedActor);
};
