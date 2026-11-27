#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DestructibleFirTree.generated.h"

class UCapsuleComponent;
class USceneComponent;
class UStaticMesh;
class UStaticMeshComponent;

/**
 * Handles tree impacts, directional falling and timed removal.
 */
UCLASS(Blueprintable)
class APEX_BARAGGE_API ADestructibleFirTree : public AActor
{
    GENERATED_BODY()

public:

    // Create the tree components and set the initial collision defaults.
    ADestructibleFirTree();

    // Update the tree mesh and collision when its editor properties change.
    virtual void OnConstruction(const FTransform& Transform) override;

    // Animate the fall, hold the fallen tree, then sink and remove it.
    virtual void Tick(float DeltaSeconds) override;

    // Use the shot direction or explosion origin to choose the fall direction.
    virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    // Tree components.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tree")
    TObjectPtr<USceneComponent> TreeRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tree")
    TObjectPtr<USceneComponent> FallPivot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tree")
    TObjectPtr<UStaticMeshComponent> TreeMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tree")
    TObjectPtr<UCapsuleComponent> TrunkCollision;

    // Tree appearance.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tree")
    TObjectPtr<UStaticMesh> TreeAsset;

    // Class references remain usable when a projectile's hit Blueprint has already called DestroyActor.
    UPROPERTY(EditDefaultsOnly, Category = "Tree|Impacts")
    TArray<TSubclassOf<AActor>> ProjectileClasses;

    // Fall and removal timing.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tree|Fall", meta = (ClampMin = "0.1"))
    float FallDuration = 1.1f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tree|Fall", meta = (ClampMin = "0.0"))
    float GroundHoldTime = 1.5f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tree|Fall", meta = (ClampMin = "0.1"))
    float SinkDuration = 1.25f;

    // Fall state.
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Transient, Category = "Tree|Fall")
    bool bFallen = false;

    // Start falling once in the supplied horizontal world direction.
    UFUNCTION(BlueprintCallable, Category = "Tree")
    bool FellTree(FVector Direction);

protected:

    // Bind impact handling and keep standing trees from ticking.
    virtual void BeginPlay() override;

private:

    float FallAge = 0.0f;
    double SinkDepth = 100.0;
    bool bSettled = false;
    FVector StandingLocation = FVector::ZeroVector;
    FQuat StandingRotation = FQuat::Identity;
    FQuat FallenRotation = FQuat::Identity;

    // Fit the trunk collision and mesh offset to the selected tree.
    void ConfigureMeshAndTrunk();

    // Recognize configured projectile classes or a projectile movement component.
    bool IsProjectile(const AActor* OtherActor) const;

    // Resolve the horizontal fall direction from the incoming projectile.
    FVector ImpactDirection(const AActor* OtherActor, const FHitResult& Hit) const;

    // Start falling after contact with a live vehicle or projectile.
    UFUNCTION()
    void HandleTreeHit(AActor* SelfActor, AActor* OtherActor, FVector NormalImpulse, const FHitResult& Hit);
};
