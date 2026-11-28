#include "ApexLoadingScreen.h"
#include "GameTranslationsFunctionLibrary.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/CircularThrobber.h"
#include "Components/TextBlock.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "MoviePlayer.h"
#include "ContentStreaming.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

#if WITH_EDITOR
#include "ShaderCompiler.h"
#include "AssetCompilingManager.h"
#include "WidgetBlueprint.h"
#include "Blueprint/WidgetBlueprintGeneratedClass.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/KismetEditorUtilities.h"
#endif

DEFINE_LOG_CATEGORY_STATIC(LogApexLoading, Log, All);

// Build the loading screen canvas, captions and animated Slate spinner.
void UApexLoadingScreenWidget::BuildCanvas()
{
    if (!WidgetTree) WidgetTree = NewObject<UWidgetTree>(this, TEXT("WidgetTree"));
    auto* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("LoadingCanvas"));
    WidgetTree->RootWidget = Canvas;
    // Cover the whole viewport regardless of its current resolution.
    auto* Background = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("LoadingBackground"));
    Background->SetBrushColor(FLinearColor(.008f, .012f, .01f, 1.f));
    auto* BackgroundSlot = Canvas->AddChildToCanvas(Background);
    BackgroundSlot->SetAnchors(FAnchors(0, 0, 1, 1));
    BackgroundSlot->SetOffsets(FMargin(0));
    // Centre each named label at a relative vertical position.
    auto AddLabel = [&](const TCHAR* Name, const TCHAR* Caption, float Y, int32 FontSize)
    {
        auto* Label = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), Name);
        Label->SetText(UGameTranslationsFunctionLibrary::TranslateString(Caption));
        auto Font = Label->GetFont();
        Font.Size = FontSize;
        Font.TypefaceFontName = TEXT("Regular");
        Label->SetFont(Font);
        Label->SetJustification(ETextJustify::Center);
        Label->SetColorAndOpacity(FLinearColor(.9f, .94f, .91f));
        auto* CanvasSlot = Canvas->AddChildToCanvas(Label);
        CanvasSlot->SetAnchors(FAnchors(.5f, Y));
        CanvasSlot->SetAlignment(FVector2D(.5f, .5f));
        CanvasSlot->SetPosition(FVector2D::ZeroVector);
        CanvasSlot->SetSize(FVector2D(640, 70));
    };
    AddLabel(TEXT("GameTitle"), TEXT("APEX BARRAGE"), .38f, 38);
    AddLabel(TEXT("LoadingText"), TEXT("Loading..."), .55f, 26);
    AddLabel(TEXT("LoadingHint"), TEXT("Please wait"), .75f, 16);
    // CircularThrobber animates in Slate, including while the game thread is loading the map.
    auto* Spinner =
        WidgetTree->ConstructWidget<UCircularThrobber>(UCircularThrobber::StaticClass(), TEXT("LoadingSpinner"));
    Spinner->SetNumberOfPieces(8);
    Spinner->SetPeriod(.9f);
    Spinner->SetRadius(20.f);
    auto* SpinnerSlot = Canvas->AddChildToCanvas(Spinner);
    SpinnerSlot->SetAnchors(FAnchors(.5f, .65f));
    SpinnerSlot->SetAlignment(FVector2D(.5f, .5f));
    SpinnerSlot->SetPosition(FVector2D::ZeroVector);
    SpinnerSlot->SetSize(FVector2D(60, 60));
}


// Keep the saved Designer tree or create the default screen when no root is available.
TSharedRef<SWidget> UApexLoadingScreenWidget::RebuildWidget()
{
    if (!WidgetTree || !WidgetTree->RootWidget) BuildCanvas();
    UGameTranslationsFunctionLibrary::ApplyWidgetTranslations(this);
    return Super::RebuildWidget();
}


// Load the screen class and register map loading and playback callbacks.
void UApexLoadingScreenSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    if (IsRunningDedicatedServer() || IsRunningCommandlet()) return;
    // Fall back to the native screen if the configured Blueprint cannot be loaded.
    LoadedScreenClass = ScreenWidgetClass.LoadSynchronous();
    if (!LoadedScreenClass) LoadedScreenClass = UApexLoadingScreenWidget::StaticClass();
    PreLoadHandle = FCoreUObjectDelegates::PreLoadMapWithContext.AddUObject(this, &ThisClass::BeforeLoadMap);
    if (IsMoviePlayerEnabled())
        FinishedHandle = GetMoviePlayer()->OnMoviePlaybackFinished().AddUObject(this, &ThisClass::LoadingFinished);
}


// Prepare the MoviePlayer screen for maps belonging to this game instance.
void UApexLoadingScreenSubsystem::BeforeLoadMap(const FWorldContext& Context, const FString& MapName)
{
    if (Context.OwningGameInstance != GetGameInstance()) return;
    // MoviePlayer does not run in an embedded PIE viewport. Use Standalone Game to test travel.
    if (Context.WorldType == EWorldType::PIE || !IsMoviePlayerEnabled()) return;
    CancelResourceWarmup();
    ActiveScreen = CreateWidget<UApexLoadingScreenWidget>(GetGameInstance(), LoadedScreenClass);
    if (!ActiveScreen) return;
    FLoadingScreenAttributes Attributes;
    Attributes.WidgetLoadingScreen = ActiveScreen->TakeWidget();
    Attributes.MinimumLoadingScreenDisplayTime = FMath::Clamp(MinimumDisplayTime, 0.f, 10.f);
    // Let map loading finish playback automatically; the warmup overlay handles remaining resources.
    Attributes.bAutoCompleteWhenLoadingCompletes = true;
    Attributes.bMoviesAreSkippable = false;
    Attributes.bWaitForManualStop = false;
    GetMoviePlayer()->SetupLoadingScreen(Attributes);
    // Engine's PreLoadMap handler starts playback immediately after this context-specific delegate.
    UE_LOG(LogApexLoading, Display, TEXT("Loading screen prepared: %s"), *MapName);
}


// Replace the MoviePlayer screen with an overlay while starting-view resources load.
void UApexLoadingScreenSubsystem::LoadingFinished()
{
    // The map is loaded, but its first view may still use temporary materials.
    if (!ActiveScreen) return;
    ActiveScreen = nullptr;
    UWorld* World = GetGameInstance()->GetWorld();
    if (!World || !World->IsGameWorld() || !World->GetGameViewport()) return;
    CancelResourceWarmup();
    WarmupScreen = CreateWidget<UApexLoadingScreenWidget>(GetGameInstance(), LoadedScreenClass);
    if (!WarmupScreen) return;
    // Keep the loading view above the game while the new world prepares its first frame.
    WarmupScreen->AddToViewport(10000);
    if (!WarmupScreen->IsInViewport())
    {
        WarmupScreen = nullptr;
        return;
    }
    WarmupWorld = World;
    WarmupController = World->GetFirstPlayerController();
    // Balance input locks on the same controller tracked by this warmup pass.
    if (auto* PC = WarmupController.Get())
    {
        PC->SetIgnoreMoveInput(true);
        PC->SetIgnoreLookInput(true);
    }
    // Keep rendering the world behind the overlay so texture streaming can request resources.
    // Pause gameplay while rendering and CoreTicker continue to run.
    bWasGamePaused = World->IsPaused();
    bPausedByWarmup = !bWasGamePaused && UGameplayStatics::SetGamePaused(World, true);
    // Use real elapsed time so the timeout also advances while gameplay is paused.
    ResourceWarmupStartTime = FPlatformTime::Seconds();
    ResourcesReadySince = 0.0;
    WarmupFrames = 0;
    ResourceWarmupHandle =
        FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateUObject(this, &ThisClass::TickResourceWarmup));
    UE_LOG(LogApexLoading, Display, TEXT("Map loaded; waiting for starting-view resources: %s"), *World->GetMapName());
}


// Wait for resource requests to settle, with a timeout to prevent an endless overlay.
bool UApexLoadingScreenSubsystem::TickResourceWarmup(float DeltaTime)
{
    UWorld* World = WarmupWorld.Get();
    // Stop waiting if travel replaces the world or the overlay has already been released.
    if (!World || World != GetGameInstance()->GetWorld() || !WarmupScreen)
    {
        CancelResourceWarmup();
        return false;
    }
    ++WarmupFrames;
    const double Now = FPlatformTime::Seconds();
    // Check streaming and compilation work without blocking the rendering loop.
    const int32 PendingTextures = IStreamingManager::Get().GetNumWantingResources();
    int32 PendingShaders = 0;
    int32 PendingAssets = 0;
#if WITH_EDITOR
    // Editor materials and textures may still be compiling after OpenLevel.
    if (GShaderCompilingManager) PendingShaders = GShaderCompilingManager->GetNumRemainingJobs();
    PendingAssets = FAssetCompilingManager::Get().GetNumRemainingAssets();
#endif
    const bool bBusy = IsAsyncLoading() || World->IsVisibilityRequestPending() || PendingTextures > 0 ||
                       PendingShaders > 0 || PendingAssets > 0;
    // Allow several frames for the world to discover the resources needed by its first view.
    // Require a continuous ready period so the overlay does not close between resource requests.
    if (WarmupFrames < 8 || bBusy)
        ResourcesReadySince = 0.0;
    else if (ResourcesReadySince == 0.0)
        ResourcesReadySince = Now;
    else if (Now - ResourcesReadySince >= .75)
    {
        FinishResourceWarmup();
        return false;
    }
    // Release the loading screen even if some resource requests never settle.
    if (Now - ResourceWarmupStartTime >= FMath::Max(1.f, MaximumResourceWaitTime))
    {
        UE_LOG(LogApexLoading, Warning, TEXT("Resource wait timed out: textures=%d shaders=%d assets=%d"),
               PendingTextures, PendingShaders, PendingAssets);
        FinishResourceWarmup();
        return false;
    }
    return true;
}


// Log the resource wait duration and release the loading overlay.
void UApexLoadingScreenSubsystem::FinishResourceWarmup()
{
    UE_LOG(LogApexLoading, Display, TEXT("Resource loading screen finished after %.2f seconds"),
           FPlatformTime::Seconds() - ResourceWarmupStartTime);
    CancelResourceWarmup();
}


// Remove the overlay and ticker, then restore the input and pause state owned here.
void UApexLoadingScreenSubsystem::CancelResourceWarmup()
{
    FTSTicker::GetCoreTicker().RemoveTicker(ResourceWarmupHandle);
    ResourceWarmupHandle.Reset();
    if (WarmupScreen) WarmupScreen->RemoveFromParent();
    WarmupScreen = nullptr;
    // Balance input locks on the same controller tracked by this warmup pass.
    if (auto* PC = WarmupController.Get())
    {
        // Release this input lock while preserving locks held by other systems.
        PC->SetIgnoreMoveInput(false);
        PC->SetIgnoreLookInput(false);
    }
    // Unpause only when this subsystem successfully paused the world.
    if (bPausedByWarmup && WarmupWorld.IsValid()) UGameplayStatics::SetGamePaused(WarmupWorld.Get(), false);
    bPausedByWarmup = false;
    WarmupController.Reset();
    WarmupWorld.Reset();
}


// Remove loading callbacks and release both loading screen instances.
void UApexLoadingScreenSubsystem::Deinitialize()
{
    FCoreUObjectDelegates::PreLoadMapWithContext.Remove(PreLoadHandle);
    if (IsMoviePlayerEnabled()) GetMoviePlayer()->OnMoviePlaybackFinished().Remove(FinishedHandle);
    CancelResourceWarmup();
    ActiveScreen = nullptr;
    Super::Deinitialize();
}


// Create the default loading Widget Blueprint when no saved screen exists.
bool UApexLoadingScreenLibrary::InstallLoadingScreen()
{
#if WITH_EDITOR
    constexpr const TCHAR* AssetPath = TEXT("/Game/MainMenuLevel/UI/WBP_LoadingScreen");
    // Never overwrite a screen the user has already styled in Designer.
    if (LoadObject<UWidgetBlueprint>(nullptr, TEXT("/Game/MainMenuLevel/UI/WBP_LoadingScreen.WBP_LoadingScreen")))
        return true;
    UPackage* Package = CreatePackage(AssetPath);
    auto* BP = Cast<UWidgetBlueprint>(FKismetEditorUtilities::CreateBlueprint(
        UApexLoadingScreenWidget::StaticClass(), Package, TEXT("WBP_LoadingScreen"), BPTYPE_Normal,
        UWidgetBlueprint::StaticClass(), UWidgetBlueprintGeneratedClass::StaticClass()));
    if (!BP) return false;
    // Duplicate a native preview into the saved Blueprint Designer tree.
    auto* Preview = NewObject<UApexLoadingScreenWidget>(GetTransientPackage());
    Preview->BuildCanvas();
    if (BP->WidgetTree)
        BP->WidgetTree->Rename(nullptr, GetTransientPackage(), REN_DontCreateRedirectors | REN_NonTransactional);
    BP->WidgetTree = DuplicateObject<UWidgetTree>(Preview->WidgetTree, BP, TEXT("WidgetTree"));
    BP->WidgetVariableNameToGuidMap.Reset();
    BP->WidgetTree->ForEachWidget(
        [BP](UWidget* Widget)
        {
            Widget->bIsVariable = false;
            BP->WidgetVariableNameToGuidMap.Add(Widget->GetFName(), FGuid::NewGuid());
        });
    // Compile the new tree and register the Blueprint as an editor asset.
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(BP);
    FKismetEditorUtilities::CompileBlueprint(BP);
    FAssetRegistryModule::AssetCreated(BP);
    BP->MarkPackageDirty();
    return BP->Status != BS_Error;
#else
    return false;
#endif
}


// List saved loading widget names and classes for editor inspection.
FString UApexLoadingScreenLibrary::InspectLoadingScreen()
{
    FString Result;
#if WITH_EDITOR
    auto* BP =
        LoadObject<UWidgetBlueprint>(nullptr, TEXT("/Game/MainMenuLevel/UI/WBP_LoadingScreen.WBP_LoadingScreen"));
    if (!BP || !BP->WidgetTree) return TEXT("Missing loading screen");
    BP->WidgetTree->ForEachWidget(
        [&Result](UWidget* Widget)
        {
            Result += Widget->GetName() + TEXT(" : ") + Widget->GetClass()->GetName() + TEXT("\n");
        });
#endif
    return Result;
}
