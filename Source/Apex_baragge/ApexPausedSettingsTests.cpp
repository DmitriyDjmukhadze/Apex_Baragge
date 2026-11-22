#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR
#include "ApexSettingsWidget.h"
#include "Misc/AutomationTest.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/GameUserSettings.h"
#include "Kismet/GameplayStatics.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FApexPausedSettingsTest,"Apex.Settings.PauseReturnAndRealTimeConfirmation",
    EAutomationTestFlags::ClientContext|EAutomationTestFlags::EngineFilter)

bool FApexPausedSettingsTest::RunTest(const FString&)
{
    UWorld* World=nullptr;
    for (const FWorldContext& Context:GEngine->GetWorldContexts())
        if (Context.WorldType==EWorldType::Game && Context.World() && Context.World()->GetFirstPlayerController()) {World=Context.World();break;}
    if (!TestNotNull(TEXT("Standalone game world"),World)) return false;
    auto* PC=World->GetFirstPlayerController();
    UClass* PauseClass=LoadClass<UUserWidget>(nullptr,TEXT("/Game/UI/WBP_PauseMenu.WBP_PauseMenu_C"));
    UClass* SettingsClass=LoadClass<UApexSettingsWidget>(nullptr,TEXT("/Game/MainMenuLevel/UI/WBP_Settings3.WBP_Settings3_C"));
    if (!TestNotNull(TEXT("Existing pause Blueprint"),PauseClass) || !TestNotNull(TEXT("Shared settings Blueprint"),SettingsClass)) return false;
    auto* Pause=CreateWidget<UUserWidget>(PC,PauseClass);
    Pause->SetIsFocusable(true); Pause->AddToViewport(100);
    const bool WasPaused=World->IsPaused();
    UGameplayStatics::SetGamePaused(World,true);
    TestTrue(TEXT("Game paused before opening settings"),World->IsPaused());
    auto* Screen=UApexSettingsWidget::OpenFromPause(Pause,SettingsClass);
    if (!TestNotNull(TEXT("Open shared settings from pause"),Screen)) {Pause->RemoveFromParent(); UGameplayStatics::SetGamePaused(World,WasPaused);return false;}
    TestTrue(TEXT("Shared settings visible"),Screen->IsInViewport());
    TestEqual(TEXT("Pause hidden while editing"),Pause->GetVisibility(),ESlateVisibility::Collapsed);
    Screen->BackClicked();
    TestFalse(TEXT("Back removes settings"),Screen->IsInViewport());
    TestEqual(TEXT("Back restores same pause widget"),Pause->GetVisibility(),ESlateVisibility::Visible);
    TestTrue(TEXT("Back preserves game pause"),World->IsPaused());
    Screen=UApexSettingsWidget::OpenFromPause(Pause,SettingsClass);
    if (!Screen) {Pause->RemoveFromParent(); UGameplayStatics::SetGamePaused(World,WasPaused);return false;}
    auto* GUS=GEngine->GetGameUserSettings();
    Screen->PreviousResolution=GUS->GetScreenResolution();
    Screen->PreviousWindowMode=static_cast<int32>(GUS->GetFullscreenMode());
    Screen->bPendingVideo=true; Screen->ConfirmationSeconds=1;
    Screen->StartConfirmationTimer();
    const double Deadline=FPlatformTime::Seconds()+5.0;
    TWeakObjectPtr<UApexSettingsWidget> WeakScreen=Screen;
    TWeakObjectPtr<UUserWidget> WeakPause=Pause;
    TWeakObjectPtr<UWorld> WeakWorld=World;
    ADD_LATENT_AUTOMATION_COMMAND(FFunctionLatentCommand([this,WeakScreen,WeakPause,WeakWorld,WasPaused,Deadline]()
    {
        auto* Current=WeakScreen.Get();
        if (Current && Current->bPendingVideo && FPlatformTime::Seconds()<Deadline) return false;
        if (TestNotNull(TEXT("Settings survives paused countdown"),Current))
        {
            TestFalse(TEXT("Real-time countdown expires while world paused"),Current->bPendingVideo);
            if (WeakWorld.IsValid()) TestTrue(TEXT("Countdown leaves gameplay paused"),WeakWorld->IsPaused());
            Current->BackClicked();
            if (WeakPause.IsValid()) TestEqual(TEXT("Return after rollback restores pause"),WeakPause->GetVisibility(),ESlateVisibility::Visible);
            Current->RemoveFromParent();
        }
        if (WeakPause.IsValid()) WeakPause->RemoveFromParent();
        if (WeakWorld.IsValid())
        {
            UGameplayStatics::SetGamePaused(WeakWorld.Get(),WasPaused);
            if (auto* Controller=WeakWorld->GetFirstPlayerController())
            {
                Controller->bShowMouseCursor=false;
                Controller->SetInputMode(FInputModeGameOnly());
            }
        }
        return true;
    }));
    return true;
}
#endif
