#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "EnemyAircraftMissile.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;

/**
 * Homing missile with launcher and impact handling.
 */
UCLASS(Blueprintable)
class APEX_BARAGGE_API AEnemyAircraftMissile : public AActor
{
    GENERATED_BODY()
public:

    // Create the components and set the initial defaults.
    AEnemyAircraftMissile();

    // Set the missile target and whether it depends on its launcher.
    void ConfigureLaunch(AActor* Target, bool bRequiresLauncher = false);

    // Missile.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Missile")
    TObjectPtr<USphereComponent> Collision;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Missile")
    TObjectPtr<UStaticMeshComponent> MissileMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Missile")
    TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

    // Provide the Blueprint event for missile impact effects and gameplay.
    UFUNCTION(BlueprintImplementableEvent, Category = "Missile")
    void OnMissileImpact(const FHitResult& Hit);

protected:

    // Set up the component or actor when play begins.
    virtual void BeginPlay() override;

    // Clear timers, bindings and temporary state when play ends.
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    bool bRequiresLauncher = false;

    FTimerHandle FlightDebugTimer;
    FVector LastDebugLocation = FVector::ZeroVector;
    bool bDebugWasTracking = false;

    // Draw the missile trail and report changes in target tracking.
    void DrawFlightDebug();

    // Release homing and preserve a flight direction toward the last target location.
    UFUNCTION()
    void HandleLauncherDestroyed(AActor* DestroyedLauncher);

    // Report a blocking missile impact and destroy the missile actor.
    UFUNCTION()
    void HandleProjectileStop(const FHitResult& Hit);
};
