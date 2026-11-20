#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AircraftPatrolSpawner.generated.h"

class AAutonomousAircraft;
class ATriggerBox;
class USceneComponent;
class UArrowComponent;

/**
 * Spawns one aircraft at a time and manages the respawn cycle.
 */
UCLASS(Blueprintable)
class APEX_BARAGGE_API AAircraftPatrolSpawner : public AActor
{
    GENERATED_BODY()
public:

    // Create the components and set the initial defaults.
    AAircraftPatrolSpawner();

    // Components.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UArrowComponent> SpawnPoint;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UArrowComponent> DespawnPoint;

    // Level markers.
    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Aircraft|Level Markers")
    TObjectPtr<AActor> SpawnMarker; // Optional level marker that overrides the default spawn component.

    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Aircraft|Level Markers")
    TObjectPtr<AActor> DespawnMarker; // Optional marker or trigger used as the mission exit destination.

    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Aircraft|Level Markers",
        meta = (ToolTip = "Ordered Target Points for the return flight. Place the last one on the straight approach to the exit box."))
    TArray<TObjectPtr<AActor>> ExitApproachMarkers;

    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Aircraft|Level Markers")
    TObjectPtr<ATriggerBox> PatrolZone; // Trigger volume defining the normal patrol region.

    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Aircraft|Level Markers")
    TObjectPtr<ATriggerBox> F18ReentryZone; // Optional volume used to choose a new F18 approach point.

    // Spawning.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Spawn")
    TSubclassOf<AAutonomousAircraft> AircraftClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Spawn")
    bool bAutoStart = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Spawn", meta = (ClampMin = "0"))
    double InitialDelaySeconds = 2.0; // Time before the first aircraft is spawned.

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Spawn", meta = (ClampMin = "1"))
    double RespawnDelaySeconds = 30.0; // Delay after the active aircraft has been removed.

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Spawn", meta = (ClampMin = "1"))
    double FailedSpawnRetrySeconds = 5.0; // Retry delay when the spawn location or configuration is unusable.

    // Mission.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Mission", meta = (ClampMin = "1"))
    double PatrolDurationSeconds = 120.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Mission")
    int32 RandomSeed = 12345;

    // Debug display.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aircraft|Debug")
    bool bShowFlightRoutes = false;

    // Runtime state.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|State")
    TObjectPtr<AAutonomousAircraft> ActiveAircraft; // Only one aircraft is tracked by this spawner at a time.

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|State")
    int32 TotalSpawned = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Aircraft|State")
    bool bCycleRunning = false;

    // Enable the repeating aircraft spawn cycle.
    // Repeated calls do not start a second cycle.
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Spawn")
    void StartCycle();

    // Stop spawning and optionally remove the currently active aircraft.
    // Pending spawn timers are cancelled; removing the active aircraft is optional.
    UFUNCTION(BlueprintCallable, Category = "Aircraft|Spawn")
    void StopCycle(bool bRemoveCurrentAircraft = true);
protected:

    // Set up the component or actor when play begins.
    virtual void BeginPlay() override;

    // Clear timers, bindings and temporary state when play ends.
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
private:
    FTimerHandle SpawnTimer;

    // Set the timer for the next permitted aircraft spawn.
    // A timer is scheduled only while the cycle is enabled and no aircraft is active.
    void ScheduleSpawn(double Delay);

    // Validate spawn markers, create an aircraft, and configure its mission.
    // Mission markers and patrol bounds are assigned before deferred construction finishes.
    void SpawnAircraft();

    // Clear the active aircraft and schedule the next spawn.
    UFUNCTION()
    void OnAircraftDestroyed(AActor* DestroyedActor);
};
