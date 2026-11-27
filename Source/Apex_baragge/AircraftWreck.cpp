#include "AircraftWreck.h"
#include "AutonomousAircraft.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Materials/MaterialInterface.h"

// Create a physics body which collides with terrain without blocking the convoy.
AAircraftWreck::AAircraftWreck()
{
    PrimaryActorTick.bCanEverTick = false;
    WreckBody = CreateDefaultSubobject<UBoxComponent>(TEXT("WreckBody"));
    SetRootComponent(WreckBody);
    WreckBody->SetBoxExtent(FVector(650.0, 550.0, 140.0));
    WreckBody->SetCollisionObjectType(ECC_PhysicsBody);
    WreckBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    WreckBody->SetCollisionResponseToAllChannels(ECR_Ignore);
    WreckBody->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
    WreckBody->SetCanEverAffectNavigation(false);
    WreckBody->SetNotifyRigidBodyCollision(true);
    WreckBody->BodyInstance.bUseCCD = true;
}


// Listen for the first supporting ground contact.
void AAircraftWreck::BeginPlay()
{
    Super::BeginPlay();
    WreckBody->SetNotifyRigidBodyCollision(true);
    WreckBody->OnComponentHit.AddDynamic(this, &AAircraftWreck::HandleGroundHit);
}


// Stop at the first ground contact instead of bouncing or sliding across the level.
void AAircraftWreck::HandleGroundHit(UPrimitiveComponent*, AActor*, UPrimitiveComponent* OtherComponent,
    FVector, const FHitResult& Hit)
{
    if (!bStopOnGroundImpact || bLanded || !OtherComponent
        || OtherComponent->GetCollisionObjectType() != ECC_WorldStatic || Hit.ImpactNormal.Z < 0.2) return;

    bLanded = true;
    WreckBody->SetPhysicsLinearVelocity(FVector::ZeroVector);
    WreckBody->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
    WreckBody->SetSimulatePhysics(false);
    WreckBody->SetEnableGravity(false);
    WreckBody->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}


// Copy the destroyed aircraft's appearance and continue its motion without flight control.
bool AAircraftWreck::InitializeFromAircraft(AActor* Aircraft)
{
    if (!IsValid(Aircraft)) return false;

    TArray<UStaticMeshComponent*> Meshes;
    Aircraft->GetComponents(Meshes);
    bool bHasMesh = false;
    for (UStaticMeshComponent* Source : Meshes)
    {
        if (!Source->GetStaticMesh() || !Source->IsVisible()) continue;

        auto* Mesh = NewObject<UStaticMeshComponent>(this);
        AddInstanceComponent(Mesh);
        Mesh->SetupAttachment(WreckBody);
        Mesh->SetStaticMesh(Source->GetStaticMesh());
        Mesh->SetRelativeTransform(Source->GetComponentTransform().GetRelativeTransform(Aircraft->GetActorTransform()));
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetCanEverAffectNavigation(false);
        for (int32 Index = 0; Index < Source->GetNumMaterials(); ++Index)
        {
            Mesh->SetMaterial(Index, WreckMaterial ? WreckMaterial.Get() : Source->GetMaterial(Index));
        }
        Mesh->RegisterComponent();
        bHasMesh = true;
    }
    if (!bHasMesh) return false;

    if (const auto* Plane = Cast<AAutonomousAircraft>(Aircraft))
    {
        WreckBody->SetBoxExtent(Plane->FlightBody->GetUnscaledBoxExtent());
    }
    WreckBody->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    WreckBody->SetEnableGravity(true);
    WreckBody->SetSimulatePhysics(true);
    WreckBody->SetPhysicsLinearVelocity(Aircraft->GetVelocity());
    WreckBody->SetPhysicsAngularVelocityInDegrees(FVector(15.0, 8.0, 4.0));
    SetLifeSpan(WreckLifetime);

    if (GetNetMode() != NM_DedicatedServer)
    {
        if (ExplosionEffect)
        {
            UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ExplosionEffect, GetActorLocation(),
                FRotator::ZeroRotator, ExplosionScale);
        }
        if (FireEffect)
        {
            if (auto* Fire = UNiagaraFunctionLibrary::SpawnSystemAttached(FireEffect, WreckBody, NAME_None,
                FVector::ZeroVector, FRotator::ZeroRotator, EAttachLocation::KeepRelativeOffset, true))
            {
                Fire->SetRelativeScale3D(FireScale);
            }
        }
        if (ExplosionSound)
        {
            UGameplayStatics::PlaySoundAtLocation(this, ExplosionSound, GetActorLocation(),
                1.0f, 1.0f, 0.0f, ExplosionAttenuation);
        }
    }
    return true;
}
