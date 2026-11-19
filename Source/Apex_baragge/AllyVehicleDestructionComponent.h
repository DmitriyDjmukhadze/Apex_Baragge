#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AllyVehicleDestructionComponent.generated.h"

class UNiagaraSystem;
class UNiagaraComponent;
class UMaterialInterface;
class UPrimitiveComponent;
class UDamageType;
class AController;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAllyVehicleDestroyed, AActor*, Vehicle);

UCLASS(ClassGroup = (Vehicles), meta = (BlueprintSpawnableComponent))
class APEX_BARAGGE_API UAllyVehicleDestructionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UAllyVehicleDestructionComponent();

    // Assign BP_MainMissle and BP_EnemyAirMissile in BP_AllyVehicleBase defaults.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Missiles")
    TArray<TSubclassOf<AActor>> MissileClasses;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Cannon")
    bool bCanBeDestroyedByCannon = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Cannon", meta = (EditCondition = "bCanBeDestroyedByCannon"))
    TSubclassOf<AActor> CannonProjectileClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Cannon", meta = (EditCondition = "bCanBeDestroyedByCannon", ClampMin = "1"))
    int32 CannonHitsToDestroy = 4;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Transient, Category = "Destruction|Cannon")
    int32 CannonHitsTaken = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Effects")
    TObjectPtr<UNiagaraSystem> ExplosionEffect;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Effects")
    TObjectPtr<UNiagaraSystem> FireEffect;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Effects", meta = (ClampMin = "0.0"))
    float FireDuration = 55.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Effects")
    FTransform ExplosionTransform;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Effects")
    FTransform FireTransform;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Appearance")
    TObjectPtr<UMaterialInterface> WreckMaterial;

    UPROPERTY(ReplicatedUsing = OnRep_Destroyed, VisibleAnywhere, BlueprintReadOnly, Category = "Destruction")
    bool bDestroyed = false;

    UPROPERTY(BlueprintAssignable, Category = "Destruction")
    FAllyVehicleDestroyed OnVehicleDestroyed;

    // Also usable from existing missile OnMissileImpact / OnComponentHit Blueprint events.
    UFUNCTION(BlueprintCallable, Category = "Vehicles|Destruction")
    static bool ApplyMissileImpact(AActor* Missile, const FHitResult& Hit);

    UFUNCTION(BlueprintCallable, Category = "Vehicles|Destruction")
    bool DestroyFromMissile(AActor* Missile);

    UFUNCTION(BlueprintCallable, Category = "Vehicles|Destruction")
    bool RegisterCannonHit(AActor* Projectile);

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
    UPROPERTY(Transient)
    TObjectPtr<UNiagaraComponent> ActiveFire;

    UPROPERTY(Transient)
    TObjectPtr<UNiagaraComponent> ActiveExplosion;

    FTimerHandle FireTimer;
    bool bAppliedWreck = false;
    bool bPlayedExplosion = false;
    bool bStartedFire = false;
    TSet<TWeakObjectPtr<AActor>> CountedCannonProjectiles;

    UPROPERTY(Replicated)
    double DestroyedAt = 0.0;

    UFUNCTION()
    void HandleHit(AActor* SelfActor, AActor* OtherActor, FVector NormalImpulse, const FHitResult& Hit);

    UFUNCTION()
    void HandleDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType,
        AController* Instigator, AActor* DamageCauser);

    UFUNCTION()
    void OnRep_Destroyed();

    UFUNCTION(NetMulticast, Reliable)
    void MulticastDestroyed(double ServerDestructionTime);

    void ApplyWreck(bool bPlayExplosion);
    void DestroyVehicle();
    void StopFire();
};
