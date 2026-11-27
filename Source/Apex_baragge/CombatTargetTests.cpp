#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR
#include "Misc/AutomationTest.h"
#include "AircraftWreck.h"
#include "AutonomousAircraft.h"
#include "CombatTargetLibrary.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/ProjectileMovementComponent.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatTargetDestructionTest, "Apex.Combat.AircraftDestruction",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

// Verify that a combat kill creates one falling wreck while normal removal stays unchanged.
bool FCombatTargetDestructionTest::RunTest(const FString&)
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

    const FTransform Transform(FVector(900000, 900000, 100000));
    auto* Aircraft = World->SpawnActor<AAutonomousAircraft>(AAutonomousAircraft::StaticClass(), Transform);
    auto* Projectile = World->SpawnActor<AActor>();
    if (!TestNotNull(TEXT("Aircraft"), Aircraft) || !TestNotNull(TEXT("Projectile"), Projectile)) return false;
    Aircraft->AircraftStaticMesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")));
    const FVector OriginalVelocity = Aircraft->GetVelocity();
    TestTrue(TEXT("Combat target is destroyed"), UCombatTargetLibrary::DestroyCombatTarget(Aircraft, Projectile, AAircraftWreck::StaticClass()));
    TestTrue(TEXT("Live aircraft stops existing"), Aircraft->IsActorBeingDestroyed());
    TestFalse(TEXT("A repeated kill is ignored"), UCombatTargetLibrary::DestroyCombatTarget(Aircraft, Projectile, AAircraftWreck::StaticClass()));

    TArray<AAircraftWreck*> Wrecks;
    for (TActorIterator<AAircraftWreck> It(World); It; ++It) Wrecks.Add(*It);
    TestEqual(TEXT("One physical wreck per target"), Wrecks.Num(), 1);
    if (Wrecks.Num() == 1)
    {
        auto* Wreck = Wrecks[0];
        TestTrue(TEXT("Wreck uses physics"), Wreck->WreckBody->IsSimulatingPhysics());
        TestTrue(TEXT("Wreck has gravity"), Wreck->WreckBody->IsGravityEnabled());
        TestTrue(TEXT("Wreck preserves flight velocity"), Wreck->WreckBody->GetPhysicsLinearVelocity().Equals(OriginalVelocity, 0.1));
        TestTrue(TEXT("Wreck has a 20 second cleanup timer"), FMath::IsNearlyEqual(Wreck->GetLifeSpan(), 20.0f, 0.1f));
        TestFalse(TEXT("Wreck is not a live radar target"), Wreck->ActorHasTag(TEXT("EnemyAirTarget")));
        TArray<UStaticMeshComponent*> Meshes;
        Wreck->GetComponents(Meshes);
        TestEqual(TEXT("Wreck keeps the aircraft model"), Meshes.Num(), 1);
        auto* ReturningPlane = World->SpawnActor<AAutonomousAircraft>(AAutonomousAircraft::StaticClass(), Transform);
        ReturningPlane->Destroy();
        int32 Count = 0;
        for (TActorIterator<AAircraftWreck> It(World); It; ++It) ++Count;
        TestEqual(TEXT("Normal aircraft cleanup does not create a wreck"), Count, 1);
    }
    for (auto* Wreck : Wrecks) Wreck->Destroy();

    auto* Player = World->GetFirstPlayerController();
    if (TestNotNull(TEXT("Local player controller"), Player))
    {
        UClass* WidgetClass = LoadClass<UUserWidget>(nullptr, TEXT("/Game/UI/WBP_TargedDestroyed.WBP_TargedDestroyed_C"));
        if (TestNotNull(TEXT("Authored target notification"), WidgetClass))
        {
            Projectile->SetOwner(Player);
            UCombatTargetLibrary::ShowTargetDestroyed(Projectile);
            TArray<UUserWidget*> First;
            UWidgetBlueprintLibrary::GetAllWidgetsOfClass(World, First, WidgetClass, true);
            TestEqual(TEXT("Player kill displays one notification"), First.Num(), 1);
            UCombatTargetLibrary::ShowTargetDestroyed(Projectile);
            TArray<UUserWidget*> Second;
            UWidgetBlueprintLibrary::GetAllWidgetsOfClass(World, Second, WidgetClass, true);
            TestEqual(TEXT("Rapid kills refresh rather than stack notifications"), Second.Num(), 1);
            if (!First.IsEmpty()) TestFalse(TEXT("Previous notification is removed"), First[0]->IsInViewport());
            for (auto* Widget : Second) Widget->RemoveFromParent();
            Projectile->SetOwner(nullptr);
            UCombatTargetLibrary::ShowTargetDestroyed(Projectile);
            TArray<UUserWidget*> Neutral;
            UWidgetBlueprintLibrary::GetAllWidgetsOfClass(World, Neutral, WidgetClass, true);
            TestEqual(TEXT("Unattributed destruction does not notify the player"), Neutral.Num(), 0);
        }
    }
    Projectile->Destroy();
    return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatProjectileCollisionTest, "Apex.Combat.ProjectileCollision",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

// Exercise the saved projectile Blueprint through a real collision, including a moving aircraft.
bool FCombatProjectileCollisionTest::RunTest(const FString&)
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
    UClass* PlaneClass = LoadClass<AAutonomousAircraft>(nullptr, TEXT("/Game/AI/Blueprints/Enemy/BP_EnemyTyphoon.BP_EnemyTyphoon_C"));
    UClass* BulletClass = LoadClass<AActor>(nullptr, TEXT("/Game/Blueprints/Guns/25mm/BP_Bullet.BP_Bullet_C"));
    auto* Player = World->GetFirstPlayerController();
    if (!PlaneClass || !BulletClass || !Player) return false;

    for (int32 Case = 0; Case < 6; ++Case)
    {
        const bool bPlaneMoves = Case % 3 > 0;
        const TCHAR* PlaneNames[] = {TEXT("BP_EnemyTyphoon"), TEXT("BP_EnemyF18"), TEXT("BP_EnemyDrone")};
        const FString PlanePath = FString::Printf(TEXT("/Game/AI/Blueprints/Enemy/%s.%s_C"), PlaneNames[Case % 3], PlaneNames[Case % 3]);
        PlaneClass = LoadClass<AAutonomousAircraft>(nullptr, *PlanePath);
        UClass* ProjectileClass = Case < 3 ? BulletClass : LoadClass<AActor>(nullptr,
            TEXT("/Game/Blueprints/Guns/MainMissle/BP_MainMissle.BP_MainMissle_C"));
        const FVector Start(900000, 900000 + Case * 50000, 100000);
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        auto* Plane = World->SpawnActor<AAutonomousAircraft>(PlaneClass, Start, FRotator::ZeroRotator, Params);
        Plane->SetActorTickEnabled(false);
        TestTrue(TEXT("Real aircraft retains its target tag"), Plane->ActorHasTag(TEXT("EnemyAirTarget")));
        Params.Owner = Player->GetPawn() ? static_cast<AActor*>(Player->GetPawn()) : Player;
        Params.Instigator = Player->GetPawn();
        const FVector BulletStart = Start + FVector(Plane->FlightBody->GetScaledBoxExtent().X + 500.0, 0, 0);
        auto* Bullet = World->SpawnActor<AActor>(ProjectileClass, BulletStart, FRotator(0, 180, 0), Params);
        if (auto* Movement = Bullet->FindComponentByClass<UProjectileMovementComponent>()) Movement->Deactivate();
        FHitResult Hit;
        if (Case % 3 == 2)
            Plane->Tick(0.1f);
        else if (bPlaneMoves)
            Plane->SetActorLocation(BulletStart + FVector(1000, 0, 0), true, &Hit);
        else
            Bullet->SetActorLocation(Start - FVector(1000, 0, 0), true, &Hit);
        if (Case % 3 < 2) TestTrue(TEXT("The movement produced a blocking hit"), Hit.bBlockingHit);
        TestTrue(bPlaneMoves ? TEXT("Aircraft moving into bullet creates a combat kill") : TEXT("Bullet moving into aircraft creates a combat kill"), Plane->IsActorBeingDestroyed());
        int32 WreckCount = 0;
        for (TActorIterator<AAircraftWreck> It(World); It; ++It)
        {
            ++WreckCount;
            TestNotNull(TEXT("Real wreck has an explosion effect"), It->ExplosionEffect.Get());
            It->Destroy();
        }
        TestEqual(TEXT("Physical impact creates one configured wreck"), WreckCount, 1);
        if (IsValid(Plane)) Plane->Destroy();
        if (IsValid(Bullet)) Bullet->Destroy();
    }
    return true;
}
#endif

