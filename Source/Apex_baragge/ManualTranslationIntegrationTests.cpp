#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR
#include "GameTranslationsFunctionLibrary.h"
#include "ApexSettingsWidget.h"
#include "ApexLoadingScreen.h"
#include "Blueprint/WidgetTree.h"
#include "Components/TextBlock.h"
#include "Components/ComboBoxString.h"
#include "Components/WidgetSwitcher.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Internationalization/Internationalization.h"
#include "Internationalization/Culture.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FManualTranslationIntegrationTest, "Apex.Translation.ManualApplyAndSave",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

bool FManualTranslationIntegrationTest::RunTest(const FString&)
{
    UWorld* World = nullptr;
    for (const FWorldContext& Context : GEngine->GetWorldContexts())
        if (Context.WorldType == EWorldType::Game && Context.World() && Context.World()->GetFirstPlayerController())
        { World = Context.World(); break; }
    if (!TestNotNull(TEXT("Game world"), World)) return false;
    auto* PC = World->GetFirstPlayerController();
    auto* Settings = World->GetGameInstance()->GetSubsystem<UApexSettingsSubsystem>();
    const UApexSettingsSave* Original = Settings->Preferences();
    const auto Keys = Original->KeyOverrides;
    const float Master = Original->MasterVolume, Effects = Original->EffectsVolume, Music = Original->MusicVolume;
    const FName PreviousLanguage = Original->Language;
    const FString EditorLanguage = FInternationalization::Get().GetCurrentLanguage()->GetName();
    UClass* SettingsClass = LoadClass<UApexSettingsWidget>(nullptr, TEXT("/Game/MainMenuLevel/UI/WBP_Settings3.WBP_Settings3_C"));
    UClass* MenuClass = LoadClass<UUserWidget>(nullptr, TEXT("/Game/MainMenuLevel/UI/WBP_MainMenu.WBP_MainMenu_C"));
    if (!TestNotNull(TEXT("Settings class"), SettingsClass) || !TestNotNull(TEXT("Menu class"), MenuClass)) return false;
    auto* Menu = CreateWidget<UUserWidget>(PC, MenuClass);
    auto* Screen = CreateWidget<UApexSettingsWidget>(PC, SettingsClass);
    Menu->AddToViewport();
    Screen->AddToViewport();
    TestNotNull(TEXT("Language selector"), Screen->LanguageChoice.Get());
    TestEqual(TEXT("Language choices"), Screen->LanguageChoice->GetOptionCount(), 6);
    TestEqual(TEXT("Settings page count"), Screen->Pages->GetChildrenCount(), 4);
    Screen->LanguageChoice->SetSelectedIndex(1);
    TestEqual(TEXT("Draft selection is not applied"), UGameTranslationsFunctionLibrary::GetLanguage(), PreviousLanguage);

    const TArray<FString> Titles = {TEXT("Play"), TEXT("Играть"), TEXT("Jouer"), TEXT("Spēlēt"), TEXT("开始游戏"), TEXT("Jugar")};
    for (int32 Index = 0; Index < 6; ++Index)
    {
        Screen->LanguageChoice->SetSelectedIndex(Index);
        TestTrue(TEXT("Apply settings"), Screen->CommitSettings());
        const FName Code = UGameTranslationsFunctionLibrary::LanguageCodes()[Index];
        TestEqual(TEXT("Active language"), UGameTranslationsFunctionLibrary::GetLanguage(), Code);
        auto* Loaded = Cast<UApexSettingsSave>(UGameplayStatics::LoadGameFromSlot(TEXT("ApexPlayerSettings"), 0));
        if (TestNotNull(TEXT("Saved preferences"), Loaded))
        {
            TestEqual(TEXT("Saved language"), Loaded->Language, Code);
            TestEqual(TEXT("Preserved volume"), Loaded->MasterVolume, Master);
            TestEqual(TEXT("Preserved controls"), Loaded->KeyOverrides.Num(), Keys.Num());
        }
        auto* Play = Cast<UTextBlock>(Menu->WidgetTree->FindWidget(TEXT("TXT_Play")));
        if (TestNotNull(TEXT("Existing menu play label"), Play)) TestEqual(TEXT("Open menu refreshed"), Play->GetText().ToString(), Titles[Index]);
        auto* NewMenu = CreateWidget<UUserWidget>(PC, MenuClass);
        NewMenu->AddToViewport();
        Play = Cast<UTextBlock>(NewMenu->WidgetTree->FindWidget(TEXT("TXT_Play")));
        if (TestNotNull(TEXT("Reopened play label"), Play)) TestEqual(TEXT("New menu uses selected language"), Play->GetText().ToString(), Titles[Index]);
        NewMenu->RemoveFromParent();
        TestEqual(TEXT("Editor language unchanged"), FInternationalization::Get().GetCurrentLanguage()->GetName(), EditorLanguage);
    }
    TestFalse(TEXT("Unsupported language rejected"), Settings->SavePreferences(Keys, Master, Effects, Music, TEXT("INVALID")));
    TestTrue(TEXT("Restore original preferences"), Settings->SavePreferences(Keys, Master, Effects, Music, PreviousLanguage));
    Screen->RemoveFromParent();
    Menu->RemoveFromParent();
    PC->bShowMouseCursor = false;
    PC->SetInputMode(FInputModeGameOnly());
    return true;
}
#endif
