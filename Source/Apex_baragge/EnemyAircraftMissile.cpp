#include "EnemyAircraftMissile.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "DrawDebugHelpers.h"
#include "HAL/IConsoleManager.h"

namespace
{
    TAutoConsoleVariable<int32> CVarEnemyMissileDebug(
        TEXT("ab.EnemyMissileDebug"),
        0,
        TEXT("Draw and log flight diagnostics for enemy missiles spawned while enabled."));
}

// Create the components and set the initial defaults.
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


// Set the missile target and whether it depends on its launcher.
void AEnemyAircraftMissile::ConfigureLaunch(AActor* Target, bool bInRequiresLauncher)
{
    bRequiresLauncher = bInRequiresLauncher;
    if (IsValid(Target) && Target->GetRootComponent())
    {
        ProjectileMovement->HomingTargetComponent = Target->GetRootComponent();
        ProjectileMovement->bIsHomingProjectile = true;
    }
}


// Set up the component or actor when play begins.
void AEnemyAircraftMissile::BeginPlay()
{
    Super::BeginPlay();
    if (!HasAuthority()) return;

    if (AActor* Launcher = GetOwner())
    {
        Collision->IgnoreActorWhenMoving(Launcher, true);
        if (bRequiresLauncher)
        {
            Launcher->OnDestroyed.AddDynamic(this, &AEnemyAircraftMissile::HandleLauncherDestroyed);
        }
    }
    else if (bRequiresLauncher)
    {
        HandleLauncherDestroyed(nullptr);
    }
    ProjectileMovement->OnProjectileStop.AddDynamic(this, &AEnemyAircraftMissile::HandleProjectileStop);
    ProjectileMovement->Activate();

    if (CVarEnemyMissileDebug.GetValueOnGameThread() != 0)
    {
        LastDebugLocation = GetActorLocation();
        const USceneComponent* Target = ProjectileMovement->HomingTargetComponent.Get();
        bDebugWasTracking = ProjectileMovement->bIsHomingProjectile && IsValid(Target);
        UE_LOG(LogTemp, Log, TEXT("EnemyMissileDebug %s launcher=%s target=%s tracking=%d speed=%.0f turnSetting=%.0f"),
            *GetName(), *GetNameSafe(GetOwner()), *GetNameSafe(Target ? Target->GetOwner() : nullptr),
            bDebugWasTracking, ProjectileMovement->Velocity.Size(), ProjectileMovement->HomingAccelerationMagnitude);
        GetWorldTimerManager().SetTimer(FlightDebugTimer, this, &AEnemyAircraftMissile::DrawFlightDebug, 0.05f, true);
    }
}


// Clear timers, bindings and temporary state when play ends.
void AEnemyAircraftMissile::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (FlightDebugTimer.IsValid())
    {
        GetWorldTimerManager().ClearTimer(FlightDebugTimer);
    }

    if (HasAuthority() && bRequiresLauncher)
    {
        if (AActor* Launcher = GetOwner())
        {
            Launcher->OnDestroyed.RemoveDynamic(this, &AEnemyAircraftMissile::HandleLauncherDestroyed);
        }
    }
    Super::EndPlay(EndPlayReason);
}


// Draw the missile trail and report changes in target tracking.
void AEnemyAircraftMissile::DrawFlightDebug()
{
    const bool bTracking = ProjectileMovement->bIsHomingProjectile
        && ProjectileMovement->HomingTargetComponent.IsValid();
    const FVector CurrentLocation = GetActorLocation();
#if ENABLE_DRAW_DEBUG
    DrawDebugLine(GetWorld(), LastDebugLocation, CurrentLocation,
        bTracking ? FColor::Cyan : FColor(255, 128, 0), false, 6.0f, 0, 5.0f);
#endif
    LastDebugLocation = CurrentLocation;

    if (bTracking != bDebugWasTracking)
    {
        UE_LOG(LogTemp, Log, TEXT("EnemyMissileDebug %s tracking=%d"), *GetName(), bTracking);
        bDebugWasTracking = bTracking;
    }
}


// Release homing and preserve a flight direction toward the last target location.
void AEnemyAircraftMissile::HandleLauncherDestroyed(AActor*)
{
    if (!HasAuthority() || IsActorBeingDestroyed()) return;

    if (const USceneComponent* TargetComponent = ProjectileMovement->HomingTargetComponent.Get())
    {
        const FVector LastTargetLocation = TargetComponent->GetComponentLocation();
        const FVector Direction = (LastTargetLocation - GetActorLocation()).GetSafeNormal();
        if (!Direction.IsNearlyZero())
        {
            ProjectileMovement->Velocity = Direction * ProjectileMovement->Velocity.Size();
            ProjectileMovement->UpdateComponentVelocity();
        }
    }

    ProjectileMovement->HomingTargetComponent.Reset();
    ProjectileMovement->bIsHomingProjectile = false;
}


// Report a blocking missile impact and destroy the missile actor.
void AEnemyAircraftMissile::HandleProjectileStop(const FHitResult& Hit)
{
    if (!HasAuthority() || IsActorBeingDestroyed()) return;

    if (Hit.bBlockingHit) OnMissileImpact(Hit);
    Destroy();
}

