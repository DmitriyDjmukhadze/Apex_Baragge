#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "EnemyAircraftMissile.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;

UCLASS(Blueprintable)
class APEX_BARAGGE_API AEnemyAircraftMissile : public AActor
{
    GENERATED_BODY()
public:
    AEnemyAircraftMissile();
    void ConfigureLaunch(AActor* Target, bool bRequiresLauncher = false);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Missile")
    TObjectPtr<USphereComponent> Collision;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Missile")
    TObjectPtr<UStaticMeshComponent> MissileMesh;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Missile")
    TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

    UFUNCTION(BlueprintImplementableEvent, Category = "Missile")
    void OnMissileImpact(const FHitResult& Hit);

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    bool bRequiresLauncher = false;

    FTimerHandle FlightDebugTimer;
    FVector LastDebugLocation = FVector::ZeroVector;
    bool bDebugWasTracking = false;

    void DrawFlightDebug();

    UFUNCTION()
    void HandleLauncherDestroyed(AActor* DestroyedLauncher);

    UFUNCTION()
    void HandleProjectileStop(const FHitResult& Hit);
};
