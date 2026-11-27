#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR
#include "Misc/AutomationTest.h"
#include "AircraftWreck.h"
#include "Engine/StaticMeshActor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/Material.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace
{
    // Observe a real physics landing, then verify that the wreck stays at its contact position.
    class FWaitForWreckLanding : public IAutomationLatentCommand
    {
    public:
        FWaitForWreckLanding(FAutomationTestBase* InTest, AAircraftWreck* InWreck, AActor* InFloor)
            : Test(InTest), Wreck(InWreck), Floor(InFloor), Deadline(FPlatformTime::Seconds() + 8.0) {}

        virtual bool Update() override
        {
            if (!Wreck.IsValid() || FPlatformTime::Seconds() > Deadline)
            {
                Test->AddError(TEXT("Wreck did not land before the deadline"));
                Cleanup();
                return true;
            }
            if (!Wreck->bLanded) return false;
            if (VerifyAt == 0.0)
            {
                LandingPosition = Wreck->GetActorLocation();
                VerifyAt = FPlatformTime::Seconds() + 0.5;
                Test->TestFalse(TEXT("Physics stops at ground impact"), Wreck->WreckBody->IsSimulatingPhysics());
                Test->TestTrue(TEXT("Landing preserves the cleanup timer"), Wreck->GetLifeSpan() > 0.0f);
            }
            if (FPlatformTime::Seconds() < VerifyAt) return false;
            Test->TestTrue(TEXT("Landed wreck does not bounce or slide"), Wreck->GetActorLocation().Equals(LandingPosition, 0.1));
            Cleanup();
            return true;
        }

    private:
        void Cleanup()
        {
            if (Wreck.IsValid()) Wreck->Destroy();
            if (Floor.IsValid()) Floor->Destroy();
        }
        FAutomationTestBase* Test;
        TWeakObjectPtr<AAircraftWreck> Wreck;
        TWeakObjectPtr<AActor> Floor;
        double Deadline;
        double VerifyAt = 0.0;
        FVector LandingPosition = FVector::ZeroVector;
    };
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAircraftWreckLandingTest, "Apex.Combat.WreckLanding",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

// Verify the wreck material and freeze behavior against an actual physics floor.
bool FAircraftWreckLandingTest::RunTest(const FString&)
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
    auto* Floor = World->SpawnActor<AActor>();
    auto* Ground = NewObject<UBoxComponent>(Floor);
    Floor->AddInstanceComponent(Ground);
    Floor->SetRootComponent(Ground);
    Ground->SetBoxExtent(FVector(100000, 100000, 50));
    Ground->SetCollisionObjectType(ECC_WorldStatic);
    Ground->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Ground->SetCollisionResponseToAllChannels(ECR_Block);
    Ground->RegisterComponent();
    Floor->SetActorLocation(FVector(900000, 1250000, 0));

    const FTransform Transform(FVector(900000, 1250000, 2000));
    auto* Plane = World->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), Transform);
    if (!TestNotNull(TEXT("Source mesh actor"), Plane)) { Floor->Destroy(); return false; }
    Plane->GetStaticMeshComponent()->SetMobility(EComponentMobility::Movable);
    Plane->GetStaticMeshComponent()->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")));
    auto* Wreck = World->SpawnActor<AAircraftWreck>(AAircraftWreck::StaticClass(), Transform);
    auto* Material = UMaterialInstanceDynamic::Create(UMaterial::GetDefaultMaterial(MD_Surface), Wreck);
    Wreck->WreckMaterial = Material;
    if (!TestTrue(TEXT("Wreck initialized"), Wreck->InitializeFromAircraft(Plane)))
    {
        Plane->Destroy(); Wreck->Destroy(); Floor->Destroy(); return false;
    }
    TArray<UStaticMeshComponent*> Meshes;
    Wreck->GetComponents(Meshes);
    TestEqual(TEXT("Copied aircraft mesh"), Meshes.Num(), 1);
    if (!Meshes.IsEmpty()) TestTrue(TEXT("Wreck material replaces the source material"), Meshes[0]->GetMaterial(0) == Material);
    Wreck->WreckBody->SetPhysicsLinearVelocity(FVector(2000, 0, -1000));
    Plane->Destroy();
    ADD_LATENT_AUTOMATION_COMMAND(FWaitForWreckLanding(this, Wreck, Floor));
    return true;
}
#endif


