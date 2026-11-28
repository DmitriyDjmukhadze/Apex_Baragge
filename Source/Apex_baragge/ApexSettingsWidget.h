#pragma once

#include "CoreMinimal.h"
#include "GameTranslationWidget.h"
#include "Framework/Commands/InputChord.h"
#include "ApexSettingsSubsystem.h"
#include "Containers/Ticker.h"
#include "ApexSettingsWidget.generated.h"

class UTextBlock;
class UInputKeySelector;
class UComboBoxString;
class UCheckBox;
class USlider;
class UVerticalBox;
class UCanvasPanel;
class UWidgetSwitcher;
class UBorder;
class UButton;
class UApexSettingsWidget;

/**
 * Displays one control binding and captures replacement keys.
 */
UCLASS()
class APEX_BARAGGE_API UApexKeyBindingRow : public UGameTranslationWidget
{
    GENERATED_BODY()
public:

    // Assign the owning menu and binding represented by this row.
    void Configure(UApexSettingsWidget* Menu, int32 Index, const FApexControlBinding& Binding);

    // Update the displayed key without sending a binding change back to the menu.
    void RefreshKey(FKey Key);

protected:

    // Create the binding label, key selector and default key display.
    virtual TSharedRef<SWidget> RebuildWidget() override;

private:

    // Owning menu and key selector.
    UPROPERTY(Transient)
    TObjectPtr<UApexSettingsWidget> OwnerMenu;

    UPROPERTY(Transient)
    TObjectPtr<UInputKeySelector> Selector;

    // Binding row state.
    FApexControlBinding Data;
    int32 RowIndex = INDEX_NONE;
    // Ignore selection callbacks while refreshing the displayed key from code.
    bool bUpdating = false;

    // Forward a player key selection to the owning settings menu.
    UFUNCTION()
    void KeySelected(FInputChord Key);
};

/**
 * Builds the settings menu and manages draft preferences and display confirmation.
 */
UCLASS(Blueprintable)
class APEX_BARAGGE_API UApexSettingsWidget : public UGameTranslationWidget
{
    GENERATED_BODY()
public:

    // Fallback destination when settings were opened without a pause menu.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Settings")
    TSubclassOf<UUserWidget> MainMenuClass;

    // Открывает существующие настройки и запоминает конкретное меню паузы для возврата.
    UFUNCTION(BlueprintCallable, Category="Settings", meta=(DisplayName="Open Settings From Pause", DefaultToSelf="PauseMenu"))
    static UApexSettingsWidget* OpenFromPause(UUserWidget* PauseMenu, TSubclassOf<UApexSettingsWidget> SettingsClass);

    // Validate a new key before updating the draft binding and its row.
    void ChangeBinding(int32 Index, FKey NewKey);

protected:

    // Find or rebuild the settings controls and connect their callbacks.
    virtual TSharedRef<SWidget> RebuildWidget() override;

    // Load the settings values and give the menu mouse and keyboard input.
    virtual void NativeConstruct() override;

    // Revert unconfirmed display changes and clear the confirmation timer.
    virtual void NativeDestruct() override;

    // Escape returns to the pause menu that opened settings, or to the main menu.
    virtual FReply NativeOnKeyDown(const FGeometry&, const FKeyEvent&) override;

private:

    friend class UApexSettingsInstallLibrary;
    friend class UGameTranslationsFunctionLibrary;
    friend class FManualTranslationIntegrationTest;
    friend class FApexSettingsMenuTest;
    friend class FApexPausedSettingsTest;
    void StartConfirmationTimer();
    UPROPERTY(Transient)
    TObjectPtr<UUserWidget> ReturnMenu;

    // Settings data and page controls.
    UPROPERTY(Transient)
    TObjectPtr<UApexSettingsSubsystem> Settings;

    UPROPERTY(Transient)
    TObjectPtr<UWidgetSwitcher> Pages;

    UPROPERTY(Transient)
    TObjectPtr<UCanvasPanel> MainControls;

    UPROPERTY(Transient)
    TObjectPtr<UVerticalBox> BindingList;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UApexKeyBindingRow>> BindingRows;

    UPROPERTY(Transient)
    TObjectPtr<UTextBlock> Status;

    // Language selection is a draft until Apply succeeds.
    UPROPERTY(Transient)
    TObjectPtr<UComboBoxString> LanguageChoice;

    void EnsureLanguagePage();
    void RefreshTranslatedOptions();

    UFUNCTION()
    void LanguageClicked();

    // Display confirmation controls.
    UPROPERTY(Transient)
    TObjectPtr<UBorder> Confirmation;

    UPROPERTY(Transient)
    TObjectPtr<UTextBlock> ConfirmationText;

    UPROPERTY(Transient)
    TObjectPtr<UButton> KeepButton;

    // Display settings.
    UPROPERTY(Transient)
    TObjectPtr<UComboBoxString> Resolution;

    UPROPERTY(Transient)
    TObjectPtr<UComboBoxString> WindowMode;

    UPROPERTY(Transient)
    TObjectPtr<UComboBoxString> Quality;

    UPROPERTY(Transient)
    TObjectPtr<UComboBoxString> FrameLimit;

    UPROPERTY(Transient)
    TObjectPtr<UCheckBox> VSync;

    // Audio settings.
    UPROPERTY(Transient)
    TObjectPtr<USlider> Master;

    UPROPERTY(Transient)
    TObjectPtr<USlider> Effects;

    UPROPERTY(Transient)
    TObjectPtr<USlider> Music;

    // Unsaved controls and display confirmation state.
    TArray<FApexControlBinding> DraftBindings;
    // Keep edits separate from saved preferences until the player clicks Apply.
    TMap<FString, FKey> DraftOverrides;
    TArray<FIntPoint> Resolutions;
    // Remember the display mode to restore if confirmation fails or times out.
    FIntPoint PreviousResolution;
    int32 PreviousWindowMode = 0;
    // Block another Apply operation while a display change awaits confirmation.
    bool bPendingVideo = false;
    int32 ConfirmationSeconds = 15;
    // Drive the confirmation countdown and cancel it when the menu closes.
    FTSTicker::FDelegateHandle ConfirmationTimer;

    // Create the controls, display and audio pages with the confirmation panel.
    void BuildScreen();

    // Bind the settings controls to their menu callbacks.
    void BindScreen();

    // Populate the controls with saved preferences and current display settings.
    void LoadValues();

    // Rebuild the visible rows from the draft control bindings.
    void PopulateBindings();

    // Save control, audio and display preferences.
    bool CommitSettings();

    // Show a settings message with the appropriate status colour.
    void SetStatus(const FString& Message, bool bError = false);

    // Show the controls page.
    UFUNCTION()
    void ControlsClicked();

    // Show the display page.
    UFUNCTION()
    void DisplayClicked();

    // Show the audio page.
    UFUNCTION()
    void AudioClicked();

    // Resolve pending display changes or open the main menu.
    UFUNCTION()
    void BackClicked();

    // Validate the draft settings and request confirmation for display changes.
    UFUNCTION()
    void ApplyClicked();

    // Restore the active page defaults without saving them yet.
    UFUNCTION()
    void ResetClicked();

    // Save the confirmed display mode and close the confirmation panel.
    UFUNCTION()
    void KeepClicked();

    // Restore the previous display mode and close the confirmation panel.
    UFUNCTION()
    void RevertClicked();

    // Update the countdown and revert display changes when time runs out.
    UFUNCTION()
    void ConfirmationTick();

    // Enable resolution selection only outside borderless mode.
    UFUNCTION()
    void WindowModeChanged(FString Selected, ESelectInfo::Type Type);
};
