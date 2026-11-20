#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MissileVehicleImpactComponent.generated.h"

class UProjectileMovementComponent;

// Add to both friendly and enemy missile Blueprints.
UCLASS(ClassGroup = (Weapons), meta = (BlueprintSpawnableComponent))
class APEX_BARAGGE_API UMissileVehicleImpactComponent : public UActorComponent
{
    GENERATED_BODY()

protected:

    // Set up the component or actor when play begins.
    virtual void BeginPlay() override;

    // Clear timers, bindings and temporary state when play ends.
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
    UPROPERTY(Transient)
    TObjectPtr<UProjectileMovementComponent> Movement;

    // Dispatch a stopped projectile to vehicle impact handling.
    UFUNCTION()
    void HandleStop(const FHitResult& Hit);

    // Dispatch a collision to the appropriate vehicle damage handling.
    UFUNCTION()
    void HandleHit(AActor* SelfActor, AActor* OtherActor, FVector NormalImpulse, const FHitResult& Hit);
};
