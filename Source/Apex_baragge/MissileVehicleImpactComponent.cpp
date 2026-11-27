#include "MissileVehicleImpactComponent.h"

#include "AllyVehicleDestructionComponent.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/ProjectileMovementComponent.h"

bool UMissileVehicleImpactComponent::WasFiredByPlayer(const AActor* Projectile)
{
    if (!Projectile) return false;

    if (const auto* Impact = Projectile->FindComponentByClass<UMissileVehicleImpactComponent>())
    {
        if (Impact->bCapturedShotOwnership) return Impact->bFiredByPlayer;
    }

    const AController* Shooter = Projectile->GetInstigatorController();
    if (!Shooter)
    {
        if (const APawn* OwnerPawn = Cast<APawn>(Projectile->GetOwner())) Shooter = OwnerPawn->GetController();
        else Shooter = Cast<AController>(Projectile->GetOwner());
    }
    return IsValid(Shooter) && Shooter->IsPlayerController();
}

// Set up the component or actor when play begins.
void UMissileVehicleImpactComponent::BeginPlay()
{
    Super::BeginPlay();
    AActor* Missile = GetOwner();
    if (!Missile || !Missile->HasAuthority()) return;

    bFiredByPlayer = WasFiredByPlayer(Missile);
    bCapturedShotOwnership = true;

    Missile->OnActorHit.AddDynamic(this, &UMissileVehicleImpactComponent::HandleHit);
    Movement = Missile->FindComponentByClass<UProjectileMovementComponent>();
    if (Movement) Movement->OnProjectileStop.AddDynamic(this, &UMissileVehicleImpactComponent::HandleStop);
}


// Dispatch a collision to the appropriate vehicle damage handling.
void UMissileVehicleImpactComponent::HandleHit(AActor*, AActor* OtherActor, FVector, const FHitResult&)
{
    if (!IsValid(OtherActor)) return;

    if (UAllyVehicleDestructionComponent* Destruction = OtherActor->FindComponentByClass<UAllyVehicleDestructionComponent>())
    {
        if (!Destruction->DestroyFromMissile(GetOwner())) Destruction->RegisterCannonHit(GetOwner());
    }
}


// Dispatch a stopped projectile to vehicle impact handling.
void UMissileVehicleImpactComponent::HandleStop(const FHitResult& Hit)
{
    if (Hit.bBlockingHit) UAllyVehicleDestructionComponent::ApplyMissileImpact(GetOwner(), Hit);
}


// Clear timers, bindings and temporary state when play ends.
void UMissileVehicleImpactComponent::EndPlay(const EEndPlayReason::Type Reason)
{
    if (AActor* Owner = GetOwner()) Owner->OnActorHit.RemoveDynamic(this, &UMissileVehicleImpactComponent::HandleHit);
    if (Movement) Movement->OnProjectileStop.RemoveDynamic(this, &UMissileVehicleImpactComponent::HandleStop);
    Super::EndPlay(Reason);
}

