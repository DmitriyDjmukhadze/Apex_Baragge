#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR
#include "Misc/AutomationTest.h"
#include "DestructibleFirTree.h"
#include "AllyVehicleDestructionComponent.h"
#include "Components/SceneComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/DamageEvents.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDestructibleFirTreeTest, "Apex.World.DestructibleTrees",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

bool FDestructibleFirTreeTest::RunTest(const FString&)
{
    UWorld* World = nullptr;
    for (const FWorldContext& Context : GEngine->GetWorldContexts())
        if (Context.WorldType == EWorldType::Game && Context.World() && Context.World()->HasBegunPlay())
        {
            World = Context.World();
            break;
        }
    if (!TestNotNull(TEXT("Started game world"), World)) return false;
    UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (!TestNotNull(TEXT("Test mesh"), Cube)) return false;
    TArray<AActor*> Spawned;
    auto Tree = [&](double Offset)
    {
        const FTransform Transform(FVector(900000 + Offset, 900000, 10000));
        auto* Actor = World->SpawnActorDeferred<ADestructibleFirTree>(ADestructibleFirTree::StaticClass(),
            Transform, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
        if (!Actor) return Actor;
        Actor->TreeAsset = Cube;
        Actor->ProjectileClasses.Add(AActor::StaticClass());
        Actor->FallDuration = 1.0f;
        Actor->GroundHoldTime = 1.5f;
        Actor->SinkDuration = 1.0f;
        Actor->FinishSpawning(Transform);
        Spawned.Add(Actor);
        return Actor;
    };
    ADestructibleFirTree* ShotTree = Tree(0);
    ADestructibleFirTree* VehicleTree = Tree(1000);
    ADestructibleFirTree* DamageTree = Tree(2000);
    if (!ShotTree || !VehicleTree || !DamageTree)
    {
        for (AActor* A : Spawned) if (IsValid(A)) A->Destroy();
        AddError(TEXT("Could not spawn test trees"));
        return false;
    }
    TestFalse(TEXT("Standing trees do not tick"), ShotTree->IsActorTickEnabled());
    TestEqual(TEXT("Standing trunk has blocking collision"), ShotTree->TrunkCollision->GetCollisionResponseToChannel(ECC_Pawn), ECR_Block);

    AActor* Projectile = World->SpawnActor<AActor>();
    Spawned.Add(Projectile);
    Projectile->Destroy();
    FHitResult ShotHit;
    ShotHit.TraceStart = ShotTree->GetActorLocation() - FVector(0, 100, 0);
    ShotHit.TraceEnd = ShotTree->GetActorLocation() + FVector(0, 100, 0);
    ShotTree->OnActorHit.Broadcast(ShotTree, Projectile, FVector::ZeroVector, ShotHit);
    TestTrue(TEXT("A hit still fells the tree after the projectile has called DestroyActor"), ShotTree->bFallen);
    TestFalse(TEXT("Subsequent hits cannot restart falling"), ShotTree->FellTree(-FVector::YAxisVector));
    TestEqual(TEXT("Falling trunk no longer blocks the vehicle"), ShotTree->TrunkCollision->GetCollisionEnabled(), ECollisionEnabled::NoCollision);
    const FVector OriginalLocation = ShotTree->GetActorLocation();
    ShotTree->Tick(1.0f);
    TestTrue(TEXT("Tree falls toward projectile travel"), FVector::DotProduct(ShotTree->FallPivot->GetUpVector(), FVector::YAxisVector) > 0.99);
    ShotTree->Tick(1.4f);
    TestTrue(TEXT("Tree remains above ground during its hold interval"), ShotTree->GetActorLocation().Equals(OriginalLocation));
    ShotTree->Tick(0.6f);
    TestTrue(TEXT("Tree sinks after the hold interval"), ShotTree->GetActorLocation().Z < OriginalLocation.Z);
    ShotTree->Tick(0.6f);
    TestTrue(TEXT("Finished tree is destroyed"), ShotTree->IsActorBeingDestroyed());

    APawn* Vehicle = World->SpawnActor<APawn>();
    Spawned.Add(Vehicle);
    USceneComponent* Root = NewObject<USceneComponent>(Vehicle);
    Vehicle->AddInstanceComponent(Root);
    Vehicle->SetRootComponent(Root);
    Root->RegisterComponent();
    Vehicle->SetActorLocation(VehicleTree->GetActorLocation() - FVector(100, 0, 0));
    auto* Destruction = NewObject<UAllyVehicleDestructionComponent>(Vehicle);
    Vehicle->AddInstanceComponent(Destruction);
    Destruction->RegisterComponent();
    VehicleTree->OnActorHit.Broadcast(VehicleTree, Vehicle, FVector::ZeroVector, FHitResult());
    TestTrue(TEXT("A ground vehicle contact fells the tree without relying on velocity"), VehicleTree->bFallen);
    VehicleTree->Tick(1.0f);
    TestTrue(TEXT("Vehicle pushes the tree away from itself"), FVector::DotProduct(VehicleTree->FallPivot->GetUpVector(), FVector::XAxisVector) > 0.99);

    FPointDamageEvent Damage;
    Damage.ShotDirection = -FVector::XAxisVector;
    DamageTree->TakeDamage(1.0f, Damage, nullptr, nullptr);
    TestTrue(TEXT("Point damage fells a standing tree"), DamageTree->bFallen);
    DamageTree->Tick(1.0f);
    TestTrue(TEXT("Point damage uses the shot direction"), FVector::DotProduct(DamageTree->FallPivot->GetUpVector(), -FVector::XAxisVector) > 0.99);
    for (AActor* A : Spawned) if (IsValid(A)) A->Destroy();
    return true;
}
#endif
