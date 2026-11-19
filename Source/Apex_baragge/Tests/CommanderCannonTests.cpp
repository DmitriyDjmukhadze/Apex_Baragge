#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "../AllyVehicleDestructionComponent.h"
#include "../MissileVehicleImpactComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCommanderCannonTest, "Apex.Convoy.CommanderCannon",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FCommanderCannonTest::RunTest(const FString&)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    if (!TestNotNull(TEXT("Test world"), World)) return false;
    GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
    World->InitializeActorsForPlay(FURL());
    APawn* Shooter = World->SpawnActor<APawn>();
    APlayerController* Controller = World->SpawnActor<APlayerController>();
    Controller->Possess(Shooter);
    TestTrue(TEXT("Player shooter"), Shooter->GetController() == Controller && Controller->IsPlayerController());

    auto CreateVehicle = [&]()
    {
        AActor* Vehicle = World->SpawnActor<AActor>();
        Vehicle->SetRootComponent(NewObject<USceneComponent>(Vehicle));
        Vehicle->Tags.Add(TEXT("EnemyAirStrikeTarget"));
        auto* Destruction = NewObject<UAllyVehicleDestructionComponent>(Vehicle);
        Vehicle->AddInstanceComponent(Destruction);
        Destruction->CannonProjectileClass = APawn::StaticClass();
        return Destruction;
    };
    auto Round = [&](APawn* Instigator)
    {
        APawn* Projectile = World->SpawnActor<APawn>();
        Projectile->SetInstigator(Instigator);
        return Projectile;
    };
    auto* Disabled = CreateVehicle();
    TestFalse(TEXT("Other vehicles opt out by default"), Disabled->RegisterCannonHit(Round(Shooter)));
    TestEqual(TEXT("Disabled counter"), Disabled->CannonHitsTaken, 0);

    for (int32 Threshold : {3, 4})
    {
        auto* Target = CreateVehicle();
        Target->bCanBeDestroyedByCannon = true;
        Target->CannonHitsToDestroy = Threshold;
        TestFalse(TEXT("Unowned / AI round ignored"), Target->RegisterCannonHit(Round(nullptr)));
        AActor* WrongClass = World->SpawnActor<AActor>();
        WrongClass->SetInstigator(Shooter);
        TestFalse(TEXT("Wrong projectile class ignored"), Target->RegisterCannonHit(WrongClass));
        for (int32 Hit = 1; Hit <= Threshold; ++Hit)
        {
            APawn* Projectile = Round(Shooter);
            TestTrue(TEXT("Accepted player round"), Target->RegisterCannonHit(Projectile));
            TestFalse(TEXT("Duplicate callback ignored"), Target->RegisterCannonHit(Projectile));
            TestEqual(TEXT("One count per round"), Target->CannonHitsTaken, Hit);
            TestEqual(TEXT("Destroyed only at threshold"), Target->bDestroyed, Hit == Threshold);
        }
        TestFalse(TEXT("Attack tag removed"), Target->GetOwner()->ActorHasTag(TEXT("EnemyAirStrikeTarget")));
        TestTrue(TEXT("Requested destroyed tag"), Target->GetOwner()->ActorHasTag(TEXT("Destried")));
        TestTrue(TEXT("Convoy wreck tag retained"), Target->GetOwner()->ActorHasTag(TEXT("DestroyedVehicle")));
        TestFalse(TEXT("Wreck ignores new rounds"), Target->RegisterCannonHit(Round(Shooter)));
    }
    auto* MissileTarget = CreateVehicle();
    MissileTarget->MissileClasses.Add(AActor::StaticClass());
    TestTrue(TEXT("Missile still destroys immediately"), MissileTarget->DestroyFromMissile(World->SpawnActor<AActor>()));
    TestTrue(TEXT("Missile destroyed state"), MissileTarget->bDestroyed);

    // Exercise the real bullet graph: ActorHit must count before its ComponentHit destroys it.
    UClass* BulletClass = LoadClass<AActor>(nullptr, TEXT("/Game/Blueprints/Guns/25mm/BP_Bullet.BP_Bullet_C"));
    if (TestNotNull(TEXT("Real BP_Bullet class"), BulletClass))
    {
        auto* Target = CreateVehicle();
        AActor* Vehicle = Target->GetOwner();
        auto* Body = NewObject<UBoxComponent>(Vehicle);
        Vehicle->SetRootComponent(Body);
        Body->SetCollisionProfileName(TEXT("BlockAllDynamic"));
        Body->RegisterComponent();
        Target->bCanBeDestroyedByCannon = true;
        Target->CannonProjectileClass = BulletClass;
        Target->CannonHitsToDestroy = 4;
        Target->RegisterComponent();
        Vehicle->DispatchBeginPlay();
        for (int32 HitIndex = 1; HitIndex <= 4; ++HitIndex)
        {
            FActorSpawnParameters Params;
            Params.Owner = Shooter;
            Params.Instigator = Shooter;
            Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
            AActor* Bullet = World->SpawnActor<AActor>(BulletClass, FTransform::Identity, Params);
            if (!TestNotNull(TEXT("Spawned real bullet"), Bullet)) break;
            auto* Impact = Bullet->FindComponentByClass<UMissileVehicleImpactComponent>();
            if (!TestNotNull(TEXT("BP_Bullet has saved impact component"), Impact)) break;
            Bullet->DispatchBeginPlay();
            auto* Collision = Cast<UPrimitiveComponent>(Bullet->GetRootComponent());
            if (!TestNotNull(TEXT("Bullet collision"), Collision)) break;
            FHitResult Hit(Vehicle, Body, FVector::ZeroVector, FVector::UpVector);
            Hit.bBlockingHit = true;
            Bullet->DispatchBlockingHit(Collision, Body, true, Hit);
            TestEqual(TEXT("Real bullet event counted exactly once"), Target->CannonHitsTaken, HitIndex);
            TestTrue(TEXT("BP_Bullet deletes itself after hit"), Bullet->IsActorBeingDestroyed());
            TestEqual(TEXT("Real bullet destroys only at fourth hit"), Target->bDestroyed, HitIndex == 4);
        }
    }
    World->DestroyWorld(false);
    GEngine->DestroyWorldContext(World);
    return true;
}
#endif
