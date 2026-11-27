#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AircraftWreck.generated.h"

class UBoxComponent;
class UNiagaraSystem;
class USoundBase;
class USoundAttenuation;
class UMaterialInterface;
class UPrimitiveComponent;

/**
 * Physical aircraft remains with impact effects and timed removal.
 */
UCLASS(Blueprintable)
class APEX_BARAGGE_API AAircraftWreck : public AActor
{
    GENERATED_BODY()

public:

    // Create a physics body which collides with terrain without blocking the convoy.
    AAircraftWreck();

    // Copy the destroyed aircraft's appearance and continue its motion without flight control.
    bool InitializeFromAircraft(AActor* Aircraft);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wreck")
    TObjectPtr<UBoxComponent> WreckBody;

    // Destruction effects.
    UPROPERTY(EditDefaultsOnly, Category = "Wreck|Effects")
    TObjectPtr<UNiagaraSystem> ExplosionEffect;

    UPROPERTY(EditDefaultsOnly, Category = "Wreck|Effects", meta = (ClampMin = "0.01"))
    FVector ExplosionScale = FVector::OneVector;

    UPROPERTY(EditDefaultsOnly, Category = "Wreck|Effects")
    TObjectPtr<UNiagaraSystem> FireEffect;

    UPROPERTY(EditDefaultsOnly, Category = "Wreck|Effects", meta = (ClampMin = "0.01"))
    FVector FireScale = FVector::OneVector;

    UPROPERTY(EditDefaultsOnly, Category = "Wreck|Effects")
    TObjectPtr<USoundBase> ExplosionSound;

    UPROPERTY(EditDefaultsOnly, Category = "Wreck|Effects")
    TObjectPtr<USoundAttenuation> ExplosionAttenuation;

    UPROPERTY(EditDefaultsOnly, Category = "Wreck", meta = (ClampMin = "1"))
    float WreckLifetime = 20.0f;

    // Wreck appearance and landing behavior.
    UPROPERTY(EditDefaultsOnly, Category = "Wreck|Appearance")
    TObjectPtr<UMaterialInterface> WreckMaterial;

    UPROPERTY(EditDefaultsOnly, Category = "Wreck|Landing")
    bool bStopOnGroundImpact = true;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Wreck|Landing")
    bool bLanded = false;

protected:

    // Listen for the first supporting ground contact.
    virtual void BeginPlay() override;

private:

    UFUNCTION()
    void HandleGroundHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);
};
