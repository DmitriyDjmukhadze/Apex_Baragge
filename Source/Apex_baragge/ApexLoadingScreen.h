#pragma once

#include "CoreMinimal.h"
#include "GameTranslationWidget.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Containers/Ticker.h"
#include "ApexLoadingScreen.generated.h"

class UBlueprint;
class APlayerController;
struct FWorldContext;

// The saved Blueprint owns the appearance; no Blueprint Tick or animation is needed.
UCLASS(Blueprintable)
class APEX_BARAGGE_API UApexLoadingScreenWidget : public UGameTranslationWidget
{
    GENERATED_BODY()
protected:

    // Keep the saved Designer tree or create the default screen when no root is available.
    virtual TSharedRef<SWidget> RebuildWidget() override;

private:

    friend class UApexLoadingScreenLibrary;

    // Build the loading screen canvas, captions and animated Slate spinner.
    void BuildCanvas();
};

// GameInstance survives OpenLevel. MoviePlayer renders Slate while map loading blocks the game thread.
UCLASS(Config = Game)
class APEX_BARAGGE_API UApexLoadingScreenSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:

    // Load the screen class and register map loading and playback callbacks.
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    // Remove loading callbacks and release both loading screen instances.
    virtual void Deinitialize() override;

private:

    friend class FApexLoadingScreenTest;

    // Loading screen Blueprint selected in the game configuration.
    UPROPERTY(Config)
    TSoftClassPtr<UApexLoadingScreenWidget> ScreenWidgetClass;

    // Minimum MoviePlayer display duration before the map transition can finish.
    UPROPERTY(Config)
    float MinimumDisplayTime = .5f;

    // Limit the wait if loading stalls or resources cannot become ready.
    UPROPERTY(Config)
    float MaximumResourceWaitTime = 90.f;

    // Resolved screen class retained for both loading stages.
    UPROPERTY(Transient)
    TSubclassOf<UApexLoadingScreenWidget> LoadedScreenClass;

    // Keep the UMG objects alive until MoviePlayer has released its Slate screen.
    UPROPERTY(Transient)
    TObjectPtr<UApexLoadingScreenWidget> ActiveScreen;

    // Delegate handles used to unregister loading callbacks during shutdown.
    FDelegateHandle PreLoadHandle;
    FDelegateHandle FinishedHandle;

    // Prepare the MoviePlayer screen for maps belonging to this game instance.
    void BeforeLoadMap(const FWorldContext& Context, const FString& MapName);

    // Replace the MoviePlayer screen with an overlay while starting-view resources load.
    void LoadingFinished();

    // After MoviePlayer finishes, show the same Blueprint over the loaded world.
    UPROPERTY(Transient)
    TObjectPtr<UApexLoadingScreenWidget> WarmupScreen;

    // Weak references avoid keeping a replaced world or player controller alive.
    TWeakObjectPtr<UWorld> WarmupWorld;
    TWeakObjectPtr<APlayerController> WarmupController;

    // CoreTicker callback remains active while the gameplay world is paused.
    FTSTicker::FDelegateHandle ResourceWarmupHandle;

    // Real-time timestamps for the maximum wait and continuous ready period.
    double ResourceWarmupStartTime = 0.0;
    double ResourcesReadySince = 0.0;

    // Frames observed before accepting the initial resource-ready state.
    int32 WarmupFrames = 0;

    // Remember whether another system had already paused the world.
    bool bWasGamePaused = false;

    // Only undo a pause that this warmup pass successfully requested.
    bool bPausedByWarmup = false;

    // Wait for resource requests to settle, with a timeout to prevent an endless overlay.
    bool TickResourceWarmup(float DeltaTime);

    // Log the resource wait duration and release the loading overlay.
    void FinishResourceWarmup();

    // Remove the overlay and ticker, then restore the input and pause state owned here.
    void CancelResourceWarmup();
};

/**
 * Editor helpers for creating and inspecting the saved loading screen.
 */
UCLASS()
class APEX_BARAGGE_API UApexLoadingScreenLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:

    // Create the default loading Widget Blueprint when no saved screen exists.
    UFUNCTION(BlueprintCallable, meta = (DevelopmentOnly))
    static bool InstallLoadingScreen();

    // List saved loading widget names and classes for editor inspection.
    UFUNCTION(BlueprintCallable, meta = (DevelopmentOnly))
    static FString InspectLoadingScreen();
};
