#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR
#include "Misc/AutomationTest.h"
#include "AllyVehicleDestructionComponent.h"
#include "MissileVehicleImpactComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FApexBetrayalAttributionTest, "Apex.Combat.BetrayalAttribution",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

bool FApexBetrayalAttributionTest::RunTest(const FString&)
{
    UWorld* World = nullptr;
    for (const FWorldContext& Context : GEngine->GetWorldContexts())
    {
        if (Context.WorldType == EWorldType::Game && Context.World() && Context.World()->HasBegunPlay())
        {
            World = Context.World();
            break;
        }
    }
    if (!TestNotNull(TEXT("Started game world"), World)) return false;

    TArray<AActor*> Spawned;
    auto Spawn = [&](UClass* Class)
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        AActor* Actor = World->SpawnActor<AActor>(Class, FVector(900000, 900000, 10000), FRotator::ZeroRotator, Params);
        if (Actor) Spawned.Add(Actor);
        return Actor;
    };
    auto* PC = Cast<APlayerController>(Spawn(APlayerController::StaticClass()));
    auto* Shooter = Cast<APawn>(Spawn(APawn::StaticClass()));
    if (!PC || !Shooter)
    {
        for (AActor* Actor : Spawned) if (IsValid(Actor)) Actor->Destroy();
        AddError(TEXT("Could not create test shooter"));
        return false;
    }
    PC->Possess(Shooter);

    auto Projectile = [&](bool bPlayerShot, bool bCapture = true)
    {
        AActor* Actor = Spawn(AActor::StaticClass());
        if (!Actor) return Actor;
        if (bPlayerShot)
        {
            Actor->SetInstigator(Shooter);
            Actor->SetOwner(Shooter);
        }
        if (bCapture)
        {
            auto* Impact = NewObject<UMissileVehicleImpactComponent>(Actor);
            Actor->AddInstanceComponent(Impact);
            Impact->RegisterComponent();
        }
        return Actor;
    };
    auto Vehicle = [&]()
    {
        AActor* Actor = Spawn(AActor::StaticClass());
        if (!Actor) return static_cast<UAllyVehicleDestructionComponent*>(nullptr);
        auto* Root = NewObject<UBoxComponent>(Actor);
        Root->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Actor->SetRootComponent(Root);
        Actor->AddInstanceComponent(Root);
        Root->RegisterComponent();
        auto* Destruction = NewObject<UAllyVehicleDestructionComponent>(Actor);
        Actor->AddInstanceComponent(Destruction);
        Destruction->bCanBeDestroyedByCannon = true;
        Destruction->CannonProjectileClass = AActor::StaticClass();
        Destruction->CannonHitsToDestroy = 2;
        Destruction->MissileClasses.Add(AActor::StaticClass());
        Destruction->RegisterComponent();
        return Destruction;
    };

    AActor* FirstRound = Projectile(true);
    AActor* SecondRound = Projectile(true);
    AActor* PlayerMissile = Projectile(true);
    AActor* EnemyMissile = Projectile(false);
    AActor* FallbackRound = Projectile(true, false);
    TestFalse(TEXT("Null projectile has no player attribution"), UMissileVehicleImpactComponent::WasFiredByPlayer(nullptr));
    TestTrue(TEXT("Unmodified projectile owner fallback works"), UMissileVehicleImpactComponent::WasFiredByPlayer(FallbackRound));
    TestTrue(TEXT("Player launch is captured"), UMissileVehicleImpactComponent::WasFiredByPlayer(FirstRound));
    TestFalse(TEXT("Enemy launch is not player fire"), UMissileVehicleImpactComponent::WasFiredByPlayer(EnemyMissile));
    PC->UnPossess();
    TestTrue(TEXT("In-flight round keeps attribution after shooter loses controller"), UMissileVehicleImpactComponent::WasFiredByPlayer(FirstRound));

    auto* CannonVictim = Vehicle();
    auto* MissileVictim = Vehicle();
    auto* EnemyVictim = Vehicle();
    if (CannonVictim && MissileVictim && EnemyVictim)
    {
        TestTrue(TEXT("First player cannon round accepted"), CannonVictim->RegisterCannonHit(FirstRound));
        TestFalse(TEXT("Nonfatal hit is not a destruction"), CannonVictim->bDestroyed);
        TestFalse(TEXT("Nonfatal hit does not set betrayal flag"), CannonVictim->bDestroyedByPlayer);
        TestFalse(TEXT("Repeated callback for one round is ignored"), CannonVictim->RegisterCannonHit(FirstRound));
        TestEqual(TEXT("One unique round counted"), CannonVictim->CannonHitsTaken, 1);
        TestTrue(TEXT("Second player cannon round accepted"), CannonVictim->RegisterCannonHit(SecondRound));
        TestTrue(TEXT("Fatal cannon hit destroys vehicle"), CannonVictim->bDestroyed);
        TestTrue(TEXT("Fatal cannon hit is attributed to player"), CannonVictim->bDestroyedByPlayer);
        TestFalse(TEXT("Destroyed vehicle rejects later enemy impacts"), CannonVictim->DestroyFromMissile(EnemyMissile));
        TestTrue(TEXT("Later impacts cannot change original responsibility"), CannonVictim->bDestroyedByPlayer);

        TestTrue(TEXT("Player missile destroys another vehicle"), MissileVictim->DestroyFromMissile(PlayerMissile));
        TestTrue(TEXT("Player missile has player responsibility"), MissileVictim->bDestroyedByPlayer);
        TestTrue(TEXT("Earlier player hit accepted on third vehicle"), EnemyVictim->RegisterCannonHit(FirstRound));
        TestTrue(TEXT("Enemy missile delivers fatal hit"), EnemyVictim->DestroyFromMissile(EnemyMissile));
        TestTrue(TEXT("Enemy fatal hit still destroys vehicle"), EnemyVictim->bDestroyed);
        TestFalse(TEXT("Earlier player hit does not make enemy kill a betrayal"), EnemyVictim->bDestroyedByPlayer);
    }
    else AddError(TEXT("Could not create test vehicles"));

    for (int32 Index = Spawned.Num() - 1; Index >= 0; --Index)
    {
        if (IsValid(Spawned[Index])) Spawned[Index]->Destroy();
    }
    return true;
}
#endif
