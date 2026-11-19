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
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
    UPROPERTY(Transient)
    TObjectPtr<UProjectileMovementComponent> Movement;

    UFUNCTION()
    void HandleStop(const FHitResult& Hit);

    UFUNCTION()
    void HandleHit(AActor* SelfActor, AActor* OtherActor, FVector NormalImpulse, const FHitResult& Hit);
};
