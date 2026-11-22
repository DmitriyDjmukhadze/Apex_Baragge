#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR
#include "ApexLoadingScreen.h"
#include "Misc/AutomationTest.h"
#include "Components/CanvasPanel.h"
#include "Components/CircularThrobber.h"
#include "Components/TextBlock.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Slate/WidgetRenderer.h"
#include "ImageUtils.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "RenderingThread.h"
#include "HAL/FileManager.h"
#include "MoviePlayer.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/PlayerController.h"
#include "UnrealClient.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FApexLoadingScreenTest, "Apex.Loading.CanvasAndLifecycle",
                                 EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext |
                                     EAutomationTestFlags::EngineFilter)

// Check the saved screen layout and loading subsystem lifecycle.
bool FApexLoadingScreenTest::RunTest(const FString&)
{
    // Check that an existing valley world has recovered its gameplay state after loading.
    for (const FWorldContext& Context : GEngine->GetWorldContexts())
    {
        UWorld* RealWorld = Context.World();
        if (!RealWorld || RealWorld->GetMapName() != TEXT("L_Apex_Valley") || !Context.OwningGameInstance) continue;
        auto* RealLoading = Context.OwningGameInstance->GetSubsystem<UApexLoadingScreenSubsystem>();
        TestNull(TEXT("Valley resource overlay has finished"), RealLoading->WarmupScreen.Get());
        TestFalse(TEXT("Valley is unpaused after resource loading"), RealWorld->IsPaused());
        if (auto* PC = RealWorld->GetFirstPlayerController())
        {
            TestFalse(TEXT("Movement restored after resource loading"), PC->IsMoveInputIgnored());
            TestFalse(TEXT("Look restored after resource loading"), PC->IsLookInputIgnored());
        }
    }
    // Verify that the saved Blueprint retained its canvas root and native spinner.
    const FString SavedTree = UApexLoadingScreenLibrary::InspectLoadingScreen();
    TestTrue(TEXT("Saved Canvas root survives reload"), SavedTree.Contains(TEXT("LoadingCanvas : CanvasPanel")));
    TestTrue(TEXT("Saved native Slate spinner"), SavedTree.Contains(TEXT("LoadingSpinner : CircularThrobber")));
    // Use a separate game instance to exercise the subsystem lifecycle.
    auto* Game = NewObject<UGameInstance>(GEngine);
    Game->InitializeStandalone();
    UWorld* World = Game->GetWorld();
    World->InitializeActorsForPlay(FURL());
    Game->GetWorldContext()->GameViewport = GEngine->GameViewport;
    auto* Subsystem = Game->GetSubsystem<UApexLoadingScreenSubsystem>();
    if (!TestNotNull(TEXT("Loading subsystem auto-created"), Subsystem)) return false;
    TestNotNull(TEXT("Screen class configured and loaded"), Subsystem->LoadedScreenClass.Get());
    auto* Screen = CreateWidget<UApexLoadingScreenWidget>(Game, Subsystem->LoadedScreenClass);
    if (TestNotNull(TEXT("Saved screen creates widget"), Screen))
    {
        Screen->TakeWidget();
        TestNotNull(TEXT("UMG root remains Canvas"), Cast<UCanvasPanel>(Screen->GetRootWidget()));
        auto* Caption = Cast<UTextBlock>(Screen->GetWidgetFromName(TEXT("LoadingText")));
        if (TestNotNull(TEXT("Loading caption"), Caption))
            TestEqual(TEXT("English loading caption"), Caption->GetText().ToString(), FString(TEXT("Loading...")));
        TestNotNull(TEXT("Spinner available"), Screen->GetWidgetFromName(TEXT("LoadingSpinner")));
        // Render a preview only when a graphics device is available.
        if (!FParse::Param(FCommandLine::Get(), TEXT("nullrhi")))
        {
            auto* Renderer = new FWidgetRenderer(true);
            UTextureRenderTarget2D* Target = Renderer->DrawWidget(Screen->TakeWidget(), FVector2D(1280, 720));
            TArray<FColor> Pixels;
            FReadSurfaceDataFlags Flags;
            Flags.SetLinearToGamma(false);
            if (Target && Target->GameThread_GetRenderTargetResource()->ReadPixels(Pixels, Flags))
            {
                TArray64<uint8> Png;
                FImageUtils::PNGCompressImageArray(1280, 720, Pixels, Png);
                IFileManager::Get().MakeDirectory(*(FPaths::ProjectSavedDir() / TEXT("Automation")), true);
                TestTrue(TEXT("Loading preview saved"),
                         FFileHelper::SaveArrayToFile(
                             Png, *(FPaths::ProjectSavedDir() / TEXT("Automation/LoadingScreen.png"))));
            }
            else
                AddError(TEXT("Could not render loading screen"));
            BeginCleanup(Renderer);
        }
    }
    // Ignore map notifications for other game instances and embedded PIE viewports.
    FWorldContext ForeignContext;
    ForeignContext.WorldType = EWorldType::Game;
    Subsystem->BeforeLoadMap(ForeignContext, TEXT("ForeignWorld"));
    TestNull(TEXT("Other GameInstance ignored"), Subsystem->ActiveScreen.Get());
    FWorldContext PIEContext;
    PIEContext.WorldType = EWorldType::PIE;
    PIEContext.OwningGameInstance = Game;
    Subsystem->BeforeLoadMap(PIEContext, TEXT("PIE"));
    TestNull(TEXT("Embedded PIE skipped"), Subsystem->ActiveScreen.Get());
    // Exercise the transition from MoviePlayer to the resource overlay and its cleanup.
    if (IsMoviePlayerEnabled())
    {
        FWorldContext GameContext;
        GameContext.WorldType = EWorldType::Game;
        GameContext.OwningGameInstance = Game;
        Subsystem->BeforeLoadMap(GameContext, TEXT("LoadingTest"));
        TestNotNull(TEXT("Real travel retains loading widget"), Subsystem->ActiveScreen.Get());
        TestTrue(TEXT("MoviePlayer ready"), GetMoviePlayer()->LoadingScreenIsPrepared());
        GetMoviePlayer()->SetupLoadingScreen(FLoadingScreenAttributes());
        Subsystem->LoadingFinished();
        TestNull(TEXT("Finished load releases widget"), Subsystem->ActiveScreen.Get());
        TestNotNull(TEXT("Map completion keeps a resource overlay"), Subsystem->WarmupScreen.Get());
        TestTrue(TEXT("Resource overlay visible"), Subsystem->WarmupScreen && Subsystem->WarmupScreen->IsInViewport());
        TestTrue(TEXT("First frame keeps loading screen"), Subsystem->TickResourceWarmup(1.f / 60.f));
        Subsystem->CancelResourceWarmup();
        TestNull(TEXT("Cancel removes resource overlay"), Subsystem->WarmupScreen.Get());
        TestFalse(TEXT("Cancel removes readiness ticker"), Subsystem->ResourceWarmupHandle.IsValid());
    }
    // Detach the borrowed viewport before destroying the temporary game and world.
    Game->GetWorldContext()->GameViewport = nullptr;
    Game->Shutdown();
    World->DestroyWorld(false);
    GEngine->DestroyWorldContext(World);
    return true;
}
#endif
