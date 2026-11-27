#include "AllyVehicleDestructionComponent.h"
#include "CombatTargetLibrary.h"
#include "AllyVehicleBridge.h"
#include "MissileVehicleImpactComponent.h"
#include "AIController.h"
#include "BrainComponent.h"
#include "Components/MeshComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/MovementComponent.h"
#include "Net/UnrealNetwork.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "TimerManager.h"

// Create the components and set the initial defaults.
UAllyVehicleDestructionComponent::UAllyVehicleDestructionComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    SetIsReplicatedByDefault(true);
    FireTransform.SetLocation(FVector(0.0, 0.0, 100.0));
    ExplosionTransform.SetLocation(FVector(0.0, 0.0, 50.0));
}


// Set up the component or actor when play begins.
void UAllyVehicleDestructionComponent::BeginPlay()
{
    Super::BeginPlay();
    AActor* Owner = GetOwner();
    if (!Owner) return;

    if (Owner->HasAuthority())
    {
        Owner->OnActorHit.AddDynamic(this, &UAllyVehicleDestructionComponent::HandleHit);
        Owner->OnTakeAnyDamage.AddDynamic(this, &UAllyVehicleDestructionComponent::HandleDamage);
        if (UPrimitiveComponent* Body = Cast<UPrimitiveComponent>(Owner->GetRootComponent()))
        {
            Body->SetNotifyRigidBodyCollision(true);
        }
    }
    if (bDestroyed) ApplyWreck(false);
}


// Find the struck vehicle destruction component and dispatch the impact.
bool UAllyVehicleDestructionComponent::ApplyMissileImpact(AActor* Missile, const FHitResult& Hit)
{
    AActor* Vehicle = Hit.GetActor();
    UAllyVehicleDestructionComponent* Component = IsValid(Vehicle)
        ? Vehicle->FindComponentByClass<UAllyVehicleDestructionComponent>() : nullptr;
    return Component && (Component->DestroyFromMissile(Missile) || Component->RegisterCannonHit(Missile));
}


// Accept configured missile classes and destroy the vehicle once.
bool UAllyVehicleDestructionComponent::DestroyFromMissile(AActor* Missile)
{
    AActor* Owner = GetOwner();
    if (!IsValid(Owner) || !Owner->HasAuthority() || bDestroyed || !Missile) return false;

    // Collision callbacks can run after the missile's Blueprint has requested DestroyActor.
    if (!IsValid(Missile) && !Missile->IsActorBeingDestroyed()) return false;

    const bool bAccepted = MissileClasses.ContainsByPredicate([Missile](const TSubclassOf<AActor>& Type)
    {
        return Type && Missile->IsA(Type);
    });
    if (!bAccepted) return false;

    DestroyVehicle(Missile);
    return true;
}


// Validate and count a unique cannon projectile from the player.
// The same projectile cannot be counted twice through collision and damage callbacks.
bool UAllyVehicleDestructionComponent::RegisterCannonHit(AActor* Projectile)
{
    AActor* Owner = GetOwner();
    if (!IsValid(Owner) || !Owner->HasAuthority() || bDestroyed || !bCanBeDestroyedByCannon
        || !Projectile || !CannonProjectileClass) return false;

    if (!IsValid(Projectile) && !Projectile->IsActorBeingDestroyed()) return false;

    if (!Projectile->IsA(CannonProjectileClass)) return false;

    if (!UMissileVehicleImpactComponent::WasFiredByPlayer(Projectile)) return false;

    const TWeakObjectPtr<AActor> Key(Projectile);
    if (CountedCannonProjectiles.Contains(Key)) return false;

    // A round can report both a collision and damage; count that round once.
    CountedCannonProjectiles.Add(Key);
    ++CannonHitsTaken;
    if (CannonHitsTaken >= FMath::Max(1, CannonHitsToDestroy)) DestroyVehicle(Projectile);
    return true;
}


// Replicate destruction state and trigger wreck effects and notifications.
void UAllyVehicleDestructionComponent::DestroyVehicle(AActor* DamageCauser)
{
    AActor* Owner = GetOwner();
    if (!IsValid(Owner) || !Owner->HasAuthority() || bDestroyed) return;

    // Snapshot the fatal shooter's allegiance before wreck effects or Blueprint callbacks.
    bDestroyedByPlayer = UMissileVehicleImpactComponent::WasFiredByPlayer(DamageCauser);
    bDestroyed = true;
    DestroyedAt = GetWorld()->GetTimeSeconds();

    // Apply the persistent state before broadcasting any user effects or notifying the convoy.
    // Persistent wreck changes are applied once; temporary effects are tracked separately.
    ApplyWreck(true);
    Owner->ForceNetUpdate();
    MulticastDestroyed(DestroyedAt);
    if (bDestroyedByPlayer) UCombatTargetLibrary::ShowTargetDestroyed(DamageCauser);
    OnVehicleDestroyed.Broadcast(Owner);
}


// Dispatch a collision to the appropriate vehicle damage handling.
void UAllyVehicleDestructionComponent::HandleHit(AActor*, AActor* OtherActor, FVector, const FHitResult&)
{
    if (!DestroyFromMissile(OtherActor)) RegisterCannonHit(OtherActor);
}


// Dispatch positive actor damage to missile or cannon hit handling.
void UAllyVehicleDestructionComponent::HandleDamage(AActor*, float Damage, const UDamageType*,
    AController*, AActor* DamageCauser)
{
    if (Damage > 0.0f && !DestroyFromMissile(DamageCauser)) RegisterCannonHit(DamageCauser);
}


// Apply persistent wreck state when destruction is replicated to a client.
void UAllyVehicleDestructionComponent::OnRep_Destroyed()
{
    if (bDestroyed) ApplyWreck(false);
}


// Play destruction effects on receiving clients.
void UAllyVehicleDestructionComponent::MulticastDestroyed_Implementation(double ServerDestructionTime)
{
    if (GetOwner()->HasAuthority()) return;

    DestroyedAt = ServerDestructionTime;
    bDestroyed = true;
    ApplyWreck(true);
}


// Stop movement and apply wreck collision, materials, fire, and explosion effects.
// Persistent wreck changes are applied once; temporary effects are tracked separately.
void UAllyVehicleDestructionComponent::ApplyWreck(bool bPlayExplosion)
{
    AActor* Owner = GetOwner();
    if (!Owner || !Owner->GetRootComponent()) return;

    if (!bAppliedWreck)
    {
        bAppliedWreck = true;
        Owner->SetLifeSpan(0.0f);
        Owner->Tags.Remove(TEXT("EnemyAirStrikeTarget"));
        Owner->Tags.AddUnique(TEXT("Destried"));
        Owner->Tags.AddUnique(TEXT("DestroyedVehicle"));
        AllyVehicleBridge::Drive(Owner, 0.0, 0.0, true);
        Owner->SetActorTickEnabled(false);
        GetWorld()->GetTimerManager().ClearAllTimersForObject(Owner);
        if (APawn* Pawn = Cast<APawn>(Owner))
        {
            if (AAIController* Controller = Cast<AAIController>(Pawn->GetController()))
            {
                Controller->StopMovement();
                if (UBrainComponent* Brain = Controller->GetBrainComponent()) Brain->StopLogic(TEXT("Vehicle destroyed"));
                Controller->SetActorTickEnabled(false);
                GetWorld()->GetTimerManager().ClearAllTimersForObject(Controller);
            }
        }
        TInlineComponentArray<UActorComponent*> Components(Owner);
        for (UActorComponent* Component : Components)
        {
            if (UMovementComponent* Movement = Cast<UMovementComponent>(Component))
            {
                Movement->StopMovementImmediately();
                Movement->Deactivate();
            }
            Component->SetComponentTickEnabled(false);
        }

        TInlineComponentArray<UPrimitiveComponent*> Primitives(Owner);
        for (UPrimitiveComponent* Primitive : Primitives)
        {
            if (Primitive->IsSimulatingPhysics())
            {
                Primitive->SetPhysicsLinearVelocity(FVector::ZeroVector);
                Primitive->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
                Primitive->SetSimulatePhysics(false);
            }
            Primitive->SetComponentTickEnabled(false);
            if (UMeshComponent* Mesh = Cast<UMeshComponent>(Primitive))
            {
                if (WreckMaterial)
                {
                    for (int32 Index = 0; Index < Mesh->GetNumMaterials(); ++Index) Mesh->SetMaterial(Index, WreckMaterial);
                }
            }
        }
        if (UPrimitiveComponent* Body = Cast<UPrimitiveComponent>(Owner->GetRootComponent()))
        {
            Body->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
            Body->SetCollisionObjectType(ECC_WorldStatic);
            Body->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
            Body->SetCollisionResponseToChannel(ECC_Vehicle, ECR_Block);
            Body->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
            Body->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
            Body->SetCanEverAffectNavigation(true);
        }
        if (APawn* Pawn = Cast<APawn>(Owner))
        {
            if (Owner->HasAuthority()) Pawn->SetCanAffectNavigationGeneration(true, true);
        }
    }

    const auto SpawnEffect = [Owner](UNiagaraSystem* System, const FTransform& Relative)
    {
        if (!System || Owner->GetNetMode() == NM_DedicatedServer) return static_cast<UNiagaraComponent*>(nullptr);

        UNiagaraComponent* Effect = UNiagaraFunctionLibrary::SpawnSystemAttached(System,
            Owner->GetRootComponent(), NAME_None, Relative.GetLocation(), Relative.Rotator(),
            EAttachLocation::KeepRelativeOffset, true, true, ENCPoolMethod::None, false);
        if (Effect) Effect->SetRelativeScale3D(Relative.GetScale3D());
        return Effect;
    };
    if (bPlayExplosion && !bPlayedExplosion)
    {
        bPlayedExplosion = true;
        ActiveExplosion = SpawnEffect(ExplosionEffect, ExplosionTransform);
    }
    if (!bStartedFire)
    {
        bStartedFire = true;
        const AGameStateBase* GameState = GetWorld()->GetGameState();
        const double Now = GameState ? GameState->GetServerWorldTimeSeconds() : GetWorld()->GetTimeSeconds();
        const double Remaining = FMath::Max(0.0, static_cast<double>(FireDuration) - (Now - DestroyedAt));
        if (FireEffect && Remaining > 0.0)
        {
            ActiveFire = SpawnEffect(FireEffect, FireTransform);
            GetWorld()->GetTimerManager().SetTimer(FireTimer, this,
                &UAllyVehicleDestructionComponent::StopFire, static_cast<float>(Remaining), false);
        }
    }
}


// Deactivate and release the temporary fire effect.
void UAllyVehicleDestructionComponent::StopFire()
{
    if (IsValid(ActiveFire)) ActiveFire->DestroyComponent();
    ActiveFire = nullptr;
}


// Clear timers, bindings and temporary state when play ends.
void UAllyVehicleDestructionComponent::EndPlay(const EEndPlayReason::Type Reason)
{
    GetWorld()->GetTimerManager().ClearTimer(FireTimer);
    StopFire();
    if (IsValid(ActiveExplosion)) ActiveExplosion->DestroyComponent();
    if (AActor* Owner = GetOwner())
    {
        Owner->OnActorHit.RemoveDynamic(this, &UAllyVehicleDestructionComponent::HandleHit);
        Owner->OnTakeAnyDamage.RemoveDynamic(this, &UAllyVehicleDestructionComponent::HandleDamage);
    }
    Super::EndPlay(Reason);
}


// Register the fields replicated to clients.
// Base-class registrations are preserved before component fields are added.
void UAllyVehicleDestructionComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UAllyVehicleDestructionComponent, bDestroyed);
    DOREPLIFETIME(UAllyVehicleDestructionComponent, bDestroyedByPlayer);
    DOREPLIFETIME(UAllyVehicleDestructionComponent, DestroyedAt);
}


