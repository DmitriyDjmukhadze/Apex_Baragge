#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR
#include "Misc/AutomationTest.h"
#include "Blueprint/UserWidget.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FApexPauseEscapeTest,"Apex.Pause.EscapeBlueprint",
    EAutomationTestFlags::ClientContext|EAutomationTestFlags::EngineFilter)

bool FApexPauseEscapeTest::RunTest(const FString&)
{
    UWorld* World=nullptr;
    for (const FWorldContext& Context:GEngine->GetWorldContexts())
        if (Context.WorldType==EWorldType::Game && Context.World() && Context.World()->GetFirstPlayerController()) {World=Context.World();break;}
    if (!TestNotNull(TEXT("Game world"),World)) return false;
    auto* PC=World->GetFirstPlayerController();
    UClass* PauseClass=LoadClass<UUserWidget>(nullptr,TEXT("/Game/UI/WBP_PauseMenu.WBP_PauseMenu_C"));
    if (!TestNotNull(TEXT("Saved pause Blueprint"),PauseClass)) return false;
    const bool WasPaused=World->IsPaused();
    const FKeyEvent Escape(EKeys::Escape,FModifierKeysState(),0,false,0,0);
    const FKeyEvent Other(EKeys::W,FModifierKeysState(),0,false,0,0);
    for (int32 Pass=0;Pass<2;++Pass)
    {
        auto* Pause=CreateWidget<UUserWidget>(PC,PauseClass);
        Pause->AddToViewport(100);
        PC->bShowMouseCursor=true;
        PC->SetInputMode(FInputModeUIOnly().SetWidgetToFocus(Pause->TakeWidget()));
        UGameplayStatics::SetGamePaused(World,true);
        TestTrue(TEXT("Pause active before key"),World->IsPaused());
        const FEventReply OtherReply=Pause->OnKeyDown(FGeometry(),Other);
        TestFalse(TEXT("Other key returns Unhandled"),OtherReply.NativeReply.IsEventHandled());
        TestTrue(TEXT("Other key keeps pause"),World->IsPaused() && Pause->IsInViewport());
        const FEventReply EscapeReply=Pause->OnKeyDown(FGeometry(),Escape);
        TestTrue(TEXT("Escape returns Handled"),EscapeReply.NativeReply.IsEventHandled());
        TestFalse(TEXT("Escape resumes game"),World->IsPaused());
        TestFalse(TEXT("Escape removes pause widget"),Pause->IsInViewport());
        TestFalse(TEXT("Resume hides cursor"),PC->bShowMouseCursor);
        Pause->RemoveFromParent();
    }
    UGameplayStatics::SetGamePaused(World,WasPaused);
    return true;
}
#endif
