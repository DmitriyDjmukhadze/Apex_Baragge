#include "EnemyAircraftMissile.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

AEnemyAircraftMissile::AEnemyAircraftMissile()
{
    bReplicates = true;
    SetReplicateMovement(true);
    InitialLifeSpan = 15.0f;

    Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
    SetRootComponent(Collision);
    Collision->InitSphereRadius(35.0f);
    Collision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Collision->SetCollisionObjectType(ECC_WorldDynamic);
    Collision->SetCollisionResponseToAllChannels(ECR_Block);
    Collision->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    Collision->SetGenerateOverlapEvents(false);
    Collision->SetCanEverAffectNavigation(false);

    MissileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MissileMesh"));
    MissileMesh->SetupAttachment(Collision);
    MissileMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    MissileMesh->SetCanEverAffectNavigation(false);

    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
    ProjectileMovement->SetUpdatedComponent(Collision);
    ProjectileMovement->InitialSpeed = 35000.0f;
    ProjectileMovement->MaxSpeed = 50000.0f;
    ProjectileMovement->Velocity = FVector::ForwardVector;
    ProjectileMovement->bInitialVelocityInLocalSpace = true;
    ProjectileMovement->bRotationFollowsVelocity = true;
    ProjectileMovement->ProjectileGravityScale = 0.0f;
    ProjectileMovement->HomingAccelerationMagnitude = 18000.0f;
    ProjectileMovement->bForceSubStepping = true;
    ProjectileMovement->bAutoActivate = false;
}

void AEnemyAircraftMissile::ConfigureLaunch(AActor* Target)
{
    if (IsValid(Target) && Target->GetRootComponent())
    {
        ProjectileMovement->HomingTargetComponent = Target->GetRootComponent();
        ProjectileMovement->bIsHomingProjectile = true;
    }
}

void AEnemyAircraftMissile::BeginPlay()
{
    Super::BeginPlay();
    if (!HasAuthority()) return;
    if (AActor* Launcher = GetOwner()) Collision->IgnoreActorWhenMoving(Launcher, true);
    ProjectileMovement->OnProjectileStop.AddDynamic(this, &AEnemyAircraftMissile::HandleProjectileStop);
    ProjectileMovement->Activate();
}

void AEnemyAircraftMissile::HandleProjectileStop(const FHitResult& Hit)
{
    if (!HasAuthority() || IsActorBeingDestroyed()) return;
    if (Hit.bBlockingHit) OnMissileImpact(Hit);
    Destroy();
}
