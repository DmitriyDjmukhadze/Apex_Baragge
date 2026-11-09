#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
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
    void ConfigureLaunch(AActor* Target);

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

private:
    UFUNCTION()
    void HandleProjectileStop(const FHitResult& Hit);
};
