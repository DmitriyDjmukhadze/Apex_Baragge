#include "MissileVehicleImpactComponent.h"

#include "AllyVehicleDestructionComponent.h"
#include "GameFramework/Actor.h"
#include "GameFramework/ProjectileMovementComponent.h"

void UMissileVehicleImpactComponent::BeginPlay()
{
    Super::BeginPlay();
    AActor* Missile = GetOwner();
    if (!Missile || !Missile->HasAuthority()) return;
    Missile->OnActorHit.AddDynamic(this, &UMissileVehicleImpactComponent::HandleHit);
    Movement = Missile->FindComponentByClass<UProjectileMovementComponent>();
    if (Movement) Movement->OnProjectileStop.AddDynamic(this, &UMissileVehicleImpactComponent::HandleStop);
}

void UMissileVehicleImpactComponent::HandleHit(AActor*, AActor* OtherActor, FVector, const FHitResult&)
{
    if (!IsValid(OtherActor)) return;
    if (UAllyVehicleDestructionComponent* Destruction = OtherActor->FindComponentByClass<UAllyVehicleDestructionComponent>())
    {
        if (!Destruction->DestroyFromMissile(GetOwner())) Destruction->RegisterCannonHit(GetOwner());
    }
}

void UMissileVehicleImpactComponent::HandleStop(const FHitResult& Hit)
{
    if (Hit.bBlockingHit) UAllyVehicleDestructionComponent::ApplyMissileImpact(GetOwner(), Hit);
}

void UMissileVehicleImpactComponent::EndPlay(const EEndPlayReason::Type Reason)
{
    if (AActor* Owner = GetOwner()) Owner->OnActorHit.RemoveDynamic(this, &UMissileVehicleImpactComponent::HandleHit);
    if (Movement) Movement->OnProjectileStop.RemoveDynamic(this, &UMissileVehicleImpactComponent::HandleStop);
    Super::EndPlay(Reason);
}
