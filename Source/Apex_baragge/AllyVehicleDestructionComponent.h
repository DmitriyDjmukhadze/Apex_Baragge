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

/**
 * Handles vehicle damage, destruction and wreck effects.
 */
UCLASS(ClassGroup = (Vehicles), meta = (BlueprintSpawnableComponent))
class APEX_BARAGGE_API UAllyVehicleDestructionComponent : public UActorComponent
{
    GENERATED_BODY()

public:

    // Create the components and set the initial defaults.
    UAllyVehicleDestructionComponent();

    // Assign BP_MainMissle and BP_EnemyAirMissile in BP_AllyVehicleBase defaults.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Missiles")
    TArray<TSubclassOf<AActor>> MissileClasses;

    // Cannon damage.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Cannon")
    bool bCanBeDestroyedByCannon = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Cannon", meta = (EditCondition = "bCanBeDestroyedByCannon"))
    TSubclassOf<AActor> CannonProjectileClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Cannon", meta = (EditCondition = "bCanBeDestroyedByCannon", ClampMin = "1"))
    int32 CannonHitsToDestroy = 4; // Number of accepted unique cannon projectiles needed for destruction.

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Transient, Category = "Destruction|Cannon")
    int32 CannonHitsTaken = 0; // Current number of accepted cannon hits.

    // Visual effects.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Effects")
    TObjectPtr<UNiagaraSystem> ExplosionEffect;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Effects")
    TObjectPtr<UNiagaraSystem> FireEffect;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Effects", meta = (ClampMin = "0.0"))
    float FireDuration = 55.0f; // How long the temporary wreck fire remains active.

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Effects")
    FTransform ExplosionTransform;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Effects")
    FTransform FireTransform;

    // Wreck appearance.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Destruction|Appearance")
    TObjectPtr<UMaterialInterface> WreckMaterial;

    // Destruction state.
    UPROPERTY(ReplicatedUsing = OnRep_Destroyed, VisibleAnywhere, BlueprintReadOnly, Category = "Destruction")
    bool bDestroyed = false;

    // Read this in OnVehicleDestroyed to distinguish a player kill from an enemy kill.
    // Only the fatal projectile determines responsibility; earlier hits do not count.
    UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "Destruction")
    bool bDestroyedByPlayer = false;

    UPROPERTY(BlueprintAssignable, Category = "Destruction")
    FAllyVehicleDestroyed OnVehicleDestroyed;

    // Also usable from existing missile OnMissileImpact / OnComponentHit Blueprint events.
    UFUNCTION(BlueprintCallable, Category = "Vehicles|Destruction")
    static bool ApplyMissileImpact(AActor* Missile, const FHitResult& Hit);

    // Accept configured missile classes and destroy the vehicle once.
    UFUNCTION(BlueprintCallable, Category = "Vehicles|Destruction")
    bool DestroyFromMissile(AActor* Missile);

    // Validate and count a unique cannon projectile from the player.
    // The same projectile cannot be counted twice through collision and damage callbacks.
    UFUNCTION(BlueprintCallable, Category = "Vehicles|Destruction")
    bool RegisterCannonHit(AActor* Projectile);

    // Register the fields replicated to clients.
    // Base-class registrations are preserved before component fields are added.
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:

    // Set up the component or actor when play begins.
    virtual void BeginPlay() override;

    // Clear timers, bindings and temporary state when play ends.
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
    TSet<TWeakObjectPtr<AActor>> CountedCannonProjectiles; // Weak references prevent counting the same projectile more than once.

    UPROPERTY(Replicated)
    double DestroyedAt = 0.0; // Server timestamp used to synchronize destruction effects.

    // Dispatch a collision to the appropriate vehicle damage handling.
    UFUNCTION()
    void HandleHit(AActor* SelfActor, AActor* OtherActor, FVector NormalImpulse, const FHitResult& Hit);

    // Dispatch positive actor damage to missile or cannon hit handling.
    UFUNCTION()
    void HandleDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType,
        AController* Instigator, AActor* DamageCauser);

    // Apply persistent wreck state when destruction is replicated to a client.
    UFUNCTION()
    void OnRep_Destroyed();

    // Send the destruction timestamp to clients through the multicast RPC.
    UFUNCTION(NetMulticast, Reliable)
    void MulticastDestroyed(double ServerDestructionTime);

    // Stop movement and apply wreck collision, materials, fire, and explosion effects.
    // Persistent wreck changes are applied once; temporary effects are tracked separately.
    void ApplyWreck(bool bPlayExplosion);

    // Replicate destruction state and trigger wreck effects and notifications.
    void DestroyVehicle(AActor* DamageCauser);

    // Deactivate and release the temporary fire effect.
    void StopFire();
};
