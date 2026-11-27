#include "DestructibleFirTree.h"

#include "AllyVehicleDestructionComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DamageEvents.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Create the tree components and set the initial collision defaults.
ADestructibleFirTree::ADestructibleFirTree()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;
    SetCanBeDamaged(true);

    TreeRoot = CreateDefaultSubobject<USceneComponent>(TEXT("TreeRoot"));
    SetRootComponent(TreeRoot);
    TreeRoot->SetMobility(EComponentMobility::Movable);

    FallPivot = CreateDefaultSubobject<USceneComponent>(TEXT("FallPivot"));
    FallPivot->SetupAttachment(TreeRoot);
    FallPivot->SetMobility(EComponentMobility::Movable);

    TreeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TreeMesh"));
    TreeMesh->SetupAttachment(FallPivot);
    TreeMesh->SetMobility(EComponentMobility::Movable);
    TreeMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    TreeMesh->SetCollisionObjectType(ECC_WorldStatic);
    TreeMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
    TreeMesh->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
    TreeMesh->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Block);
    TreeMesh->SetNotifyRigidBodyCollision(true);
    TreeMesh->SetGenerateOverlapEvents(false);
    TreeMesh->SetCanEverAffectNavigation(false);

    TrunkCollision = CreateDefaultSubobject<UCapsuleComponent>(TEXT("TrunkCollision"));
    TrunkCollision->SetupAttachment(TreeRoot);
    TrunkCollision->SetMobility(EComponentMobility::Movable);
    TrunkCollision->InitCapsuleSize(18.0f, 200.0f);
    TrunkCollision->SetRelativeLocation(FVector(0, 0, 200));
    TrunkCollision->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    TrunkCollision->SetCollisionObjectType(ECC_WorldStatic);
    TrunkCollision->SetCollisionResponseToAllChannels(ECR_Block);
    TrunkCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);
    TrunkCollision->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    TrunkCollision->SetGenerateOverlapEvents(false);
    TrunkCollision->SetNotifyRigidBodyCollision(true);
    TrunkCollision->SetCanEverAffectNavigation(false);
}


// Fit the trunk collision and mesh offset to the selected tree.
void ADestructibleFirTree::ConfigureMeshAndTrunk()
{
    if (bFallen || !TreeAsset) return;
    TreeMesh->SetStaticMesh(TreeAsset);
    const FBox Box = TreeAsset->GetBoundingBox();
    const double Height = FMath::Max(50.0, Box.GetSize().Z);
    const double Radius = FMath::Clamp(FMath::Min(Box.GetSize().X, Box.GetSize().Y) * 0.04, 8.0, 22.0);
    TreeMesh->SetRelativeLocation(FVector(0, 0, -Box.Min.Z));
    const double HalfHeight = FMath::Max(Radius, Height * 0.4);
    TrunkCollision->SetCapsuleSize(Radius, HalfHeight);
    TrunkCollision->SetRelativeLocation(FVector(0, 0, HalfHeight));
}


// Update the tree mesh and collision when its editor properties change.
void ADestructibleFirTree::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ConfigureMeshAndTrunk();
}


// Bind impact handling and keep standing trees from ticking.
void ADestructibleFirTree::BeginPlay()
{
    Super::BeginPlay();
    ConfigureMeshAndTrunk();
    OnActorHit.AddDynamic(this, &ADestructibleFirTree::HandleTreeHit);
    SetActorTickEnabled(false);
}


// Recognize configured projectile classes or a projectile movement component.
bool ADestructibleFirTree::IsProjectile(const AActor* OtherActor) const
{
    if (!OtherActor) return false;
    for (const TSubclassOf<AActor>& Type : ProjectileClasses)
    {
        if (Type && OtherActor->IsA(Type)) return true;
    }
    return OtherActor->FindComponentByClass<UProjectileMovementComponent>() != nullptr;
}


// Resolve the horizontal fall direction from the incoming projectile.
FVector ADestructibleFirTree::ImpactDirection(const AActor* OtherActor, const FHitResult& Hit) const
{
    if (const auto* Movement = OtherActor ? OtherActor->FindComponentByClass<UProjectileMovementComponent>() : nullptr)
    {
        const FVector Direction = Movement->Velocity.GetSafeNormal2D();
        if (!Direction.IsNearlyZero()) return Direction;
    }
    // A sweep's trajectory survives even when the projectile has already destroyed its components.
    FVector Direction = (Hit.TraceEnd - Hit.TraceStart).GetSafeNormal2D();
    if (!Direction.IsNearlyZero()) return Direction;
    if (OtherActor)
    {
        Direction = OtherActor->GetVelocity().GetSafeNormal2D();
        if (!Direction.IsNearlyZero()) return Direction;
        Direction = (GetActorLocation() - OtherActor->GetActorLocation()).GetSafeNormal2D();
    }
    return Direction.IsNearlyZero() ? FVector::ForwardVector : Direction;
}


// Start falling after contact with a live vehicle or projectile.
void ADestructibleFirTree::HandleTreeHit(AActor*, AActor* OtherActor, FVector, const FHitResult& Hit)
{
    if (bFallen || !OtherActor || (!IsValid(OtherActor) && !OtherActor->IsActorBeingDestroyed())) return;
    if (const APawn* Pawn = Cast<APawn>(OtherActor))
    {
        const auto* Destruction = Pawn->FindComponentByClass<UAllyVehicleDestructionComponent>();
        if (Destruction && !Destruction->bDestroyed)
        {
            FellTree(GetActorLocation() - OtherActor->GetActorLocation());
        }
    }
    else if (IsProjectile(OtherActor))
    {
        FellTree(ImpactDirection(OtherActor, Hit));
    }
}


// Use the shot direction or explosion origin to choose the fall direction.
float ADestructibleFirTree::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    const float Applied = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    if (DamageAmount <= 0.0f || bFallen) return Applied;
    FVector Direction = DamageCauser ? GetActorLocation() - DamageCauser->GetActorLocation() : FVector::ForwardVector;
    if (DamageEvent.IsOfType(FPointDamageEvent::ClassID))
        Direction = static_cast<const FPointDamageEvent&>(DamageEvent).ShotDirection;
    else if (DamageEvent.IsOfType(FRadialDamageEvent::ClassID))
        Direction = GetActorLocation() - static_cast<const FRadialDamageEvent&>(DamageEvent).Origin;
    FellTree(Direction);
    return Applied;
}


// Start falling once and clear collision so vehicles can pass.
bool ADestructibleFirTree::FellTree(FVector Direction)
{
    if (bFallen || IsActorBeingDestroyed()) return false;
    Direction = Direction.GetSafeNormal2D();
    if (Direction.IsNearlyZero()) Direction = FVector::ForwardVector;
    bFallen = true;
    FallAge = 0.0f;
    StandingLocation = GetActorLocation();
    StandingRotation = FallPivot->GetComponentQuat();
    FallenRotation = FQuat::FindBetweenNormals(FallPivot->GetUpVector(), Direction) * StandingRotation;
    TrunkCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    TreeMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SetActorTickEnabled(true);
    return true;
}


// Animate the fall, hold the fallen tree, then sink and remove it.
void ADestructibleFirTree::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!bFallen) return;
    FallAge += FMath::Max(0.0f, DeltaSeconds);
    const float FallTime = FMath::Max(0.1f, FallDuration);
    const float Alpha = FMath::Clamp(FallAge / FallTime, 0.0f, 1.0f);
    FallPivot->SetWorldRotation(FQuat::Slerp(StandingRotation, FallenRotation, Alpha * Alpha));
    if (Alpha < 1.0f) return;
    if (!bSettled)
    {
        bSettled = true;
        const FBoxSphereBounds Bounds = TreeMesh->CalcBounds(TreeMesh->GetComponentTransform());
        SinkDepth = FMath::Max(100.0, Bounds.Origin.Z + Bounds.BoxExtent.Z - StandingLocation.Z + 25.0);
    }
    const float SinkStart = FallTime + FMath::Max(0.0f, GroundHoldTime);
    if (FallAge < SinkStart) return;
    const float SinkAlpha = FMath::Clamp((FallAge - SinkStart) / FMath::Max(0.1f, SinkDuration), 0.0f, 1.0f);
    SetActorLocation(StandingLocation - FVector(0, 0, SinkDepth * SinkAlpha), false, nullptr, ETeleportType::TeleportPhysics);
    if (SinkAlpha >= 1.0f) Destroy();
}
