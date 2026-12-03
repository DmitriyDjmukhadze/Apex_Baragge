#include "ApexSettingsWidget.h"
#include "GameTranslationsFunctionLibrary.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Button.h"
#include "Components/CheckBox.h"
#include "Components/ComboBoxString.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/InputKeySelector.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/SafeZone.h"
#include "Components/ScaleBox.h"
#include "Components/ScrollBox.h"
#include "Components/SizeBox.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/WidgetSwitcher.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "GameFramework/GameUserSettings.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Styling/CoreStyle.h"
#include "TimerManager.h"

namespace
{
    // Create a text label with the shared settings font and colour.
    UTextBlock* Text(UWidgetTree* Tree, const FString& Value, int32 Size = 18)
    {
        auto* Widget = Tree->ConstructWidget<UTextBlock>();
        Widget->SetText(UGameTranslationsFunctionLibrary::TranslateString(Value));
        auto Font = Widget->GetFont();
        Font.Size = Size;
        Font.TypefaceFontName = TEXT("Regular");
        Widget->SetFont(Font);
        Widget->SetColorAndOpacity(FLinearColor(.88f, .93f, .90f));
        Widget->SetAutoWrapText(true);
        return Widget;
    }


    // Create the shared button appearance for the settings menu.
    FButtonStyle DarkButtonStyle()
    {
        FButtonStyle Style;
        FSlateBrush Brush;
        Brush.DrawAs = ESlateBrushDrawType::Box;
        Brush.TintColor = FLinearColor(.04f, .075f, .055f);
        Style.SetNormal(Brush);
        Brush.TintColor = FLinearColor(.08f, .16f, .11f);
        Style.SetHovered(Brush);
        Brush.TintColor = FLinearColor(.025f, .05f, .035f);
        Style.SetPressed(Brush);
        Style.SetNormalPadding(FMargin(12, 8));
        Style.SetPressedPadding(FMargin(12, 8));
        return Style;
    }


    // Create a settings button with its text label.
    UButton* Button(UWidgetTree* Tree, const FString& Label)
    {
        auto* Widget = Tree->ConstructWidget<UButton>();
        Widget->SetStyle(DarkButtonStyle());
        Widget->SetBackgroundColor(FLinearColor::White);
        Widget->AddChild(Text(Tree, Label));
        return Widget;
    }


    // Create a labelled dropdown and populate its options.
    UComboBoxString* Combo(UWidgetTree* Tree, UVerticalBox* Parent, const FString& Label,
                           const TArray<FString>& Options)
    {
        Parent->AddChildToVerticalBox(Text(Tree, Label))->SetPadding(FMargin(0, 12, 0, 5));
        auto* Result = Tree->ConstructWidget<UComboBoxString>();
        for (const FString& Option : Options) Result->AddOption(Option);
        Parent->AddChildToVerticalBox(Result)->SetPadding(FMargin(0, 0, 15, 2));
        return Result;
    }


    // Create a labelled volume slider with a range from zero to one.
    USlider* Volume(UWidgetTree* Tree, UVerticalBox* Parent, const FString& Label)
    {
        Parent->AddChildToVerticalBox(Text(Tree, Label))->SetPadding(FMargin(0, 20, 0, 12));
        auto* Result = Tree->ConstructWidget<USlider>();
        Result->SetMinValue(0.f);
        Result->SetMaxValue(1.f);
        Result->SetStepSize(.01f);
        Parent->AddChildToVerticalBox(Result)->SetPadding(FMargin(0, 0, 20, 10));
        return Result;
    }
    const TArray<float> Limits = {0.f, 30.f, 60.f, 90.f, 120.f, 144.f, 165.f, 240.f};
}


// Assign the owning menu and binding represented by this row.
void UApexKeyBindingRow::Configure(UApexSettingsWidget* Menu, int32 Index, const FApexControlBinding& Binding)
{
    OwnerMenu = Menu;
    RowIndex = Index;
    Data = Binding;
}


// Create the binding label, key selector and default key display.
TSharedRef<SWidget> UApexKeyBindingRow::RebuildWidget()
{
    if (!WidgetTree) WidgetTree = NewObject<UWidgetTree>(this);

    auto* Background = WidgetTree->ConstructWidget<UBorder>();

    Background->SetBrush(*FCoreStyle::Get().GetBrush(TEXT("WhiteBrush")));
    Background->SetPadding(FMargin(12.f, 6.f));
    Background->SetHorizontalAlignment(HAlign_Fill);
    Background->SetVisibility(ESlateVisibility::SelfHitTestInvisible);

    if (RowIndex % 2 == 0)
    {
        Background->SetBrushColor(FLinearColor(1.f, 1.f, 1.f, 0.08f));
    }
    else
    {
        Background->SetBrushColor(FLinearColor(0.35f, 0.35f, 0.35f, 0.08f));
    }

    auto* Box = WidgetTree->ConstructWidget<UHorizontalBox>();

    Background->AddChild(Box);
    WidgetTree->RootWidget = Background;

    auto* NameSlot = Box->AddChildToHorizontalBox(Text(WidgetTree, Data.Label.ToString(), 16));
    NameSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
    NameSlot->SetVerticalAlignment(VAlign_Center);
    Selector = WidgetTree->ConstructWidget<UInputKeySelector>();
    FTextBlockStyle KeyTextStyle;

    auto KeyFont = GetDefault<UTextBlock>()->GetFont();
    KeyFont.Size = 15;
    KeyFont.TypefaceFontName = TEXT("Regular");
    KeyTextStyle.SetFont(KeyFont);
    KeyTextStyle.SetColorAndOpacity(FSlateColor(FLinearColor::White));
    Selector->SetTextStyle(KeyTextStyle);

    auto KeyButtonStyle = DarkButtonStyle();
    KeyButtonStyle.SetNormalPadding(FMargin(4));
    KeyButtonStyle.SetPressedPadding(FMargin(4));

    Selector->SetButtonStyle(KeyButtonStyle);
    Selector->SetMargin(FMargin(0));
    Selector->SetAllowGamepadKeys(false);
    Selector->SetAllowModifierKeys(false);
    Selector->SetEscapeKeys({EKeys::Escape});
    Selector->SetKeySelectionText(UGameTranslationsFunctionLibrary::TranslateString(TEXT("Press a key...")));
    Selector->SetNoKeySpecifiedText(UGameTranslationsFunctionLibrary::TranslateString(TEXT("Select")));
    Selector->SetSelectedKey(FInputChord(Data.CurrentKey));
    Selector->OnKeySelected.AddDynamic(this, &ThisClass::KeySelected);

    auto* KeyBox = WidgetTree->ConstructWidget<USizeBox>();
    KeyBox->SetWidthOverride(205.f);
    KeyBox->SetHeightOverride(40.f);
    KeyBox->AddChild(Selector);
    Box->AddChildToHorizontalBox(KeyBox)->SetPadding(FMargin(10, 0));

    // Use short mouse button names so the default key label fits inside its column.
    FString DefaultName = Data.DefaultKey.GetDisplayName().ToString();
    if (Data.DefaultKey == EKeys::LeftMouseButton)
        DefaultName = TEXT("LMB");

    else if (Data.DefaultKey == EKeys::RightMouseButton)
        DefaultName = TEXT("RMB");

    else if (Data.DefaultKey == EKeys::MiddleMouseButton)
        DefaultName = TEXT("MMB");

    auto* Default = Text(WidgetTree, DefaultName, 14);
    Default->SetColorAndOpacity(FLinearColor(.5f, .6f, .55f));
    auto* DefaultBox = WidgetTree->ConstructWidget<USizeBox>();
    DefaultBox->SetWidthOverride(95.f);
    DefaultBox->AddChild(Default);
    Box->AddChildToHorizontalBox(DefaultBox)->SetVerticalAlignment(VAlign_Center);

    return Super::RebuildWidget();
}


// Forward a player key selection to the owning settings menu.
void UApexKeyBindingRow::KeySelected(FInputChord Key)
{
    if (!bUpdating && OwnerMenu) OwnerMenu->ChangeBinding(RowIndex, Key.Key);
}


// Update the displayed key without sending a binding change back to the menu.
void UApexKeyBindingRow::RefreshKey(FKey Key)
{
    Data.CurrentKey = Key;
    // Programmatic key changes must not be treated as new player input.
    bUpdating = true;
    if (Selector) Selector->SetSelectedKey(FInputChord(Key));
    bUpdating = false;
}


// Find or rebuild the settings controls and connect their callbacks.
TSharedRef<SWidget> UApexSettingsWidget::RebuildWidget()
{
    SetIsFocusable(true);
    // Reuse the saved Designer tree when possible; rebuild it if required controls are missing.
    if (!WidgetTree || !WidgetTree->FindWidget(TEXT("ApexSettingsRoot")))
        BuildScreen();
    else
    {
        MainControls = Cast<UCanvasPanel>(WidgetTree->FindWidget(TEXT("SettingsMainControls")));
        Pages = Cast<UWidgetSwitcher>(WidgetTree->FindWidget(TEXT("SettingsPages")));
        BindingList = Cast<UVerticalBox>(WidgetTree->FindWidget(TEXT("SettingsBindingList")));
        Status = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("SettingsStatus")));
        Confirmation = Cast<UBorder>(WidgetTree->FindWidget(TEXT("SettingsConfirmation")));
        ConfirmationText = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("SettingsConfirmationText")));
        KeepButton = Cast<UButton>(WidgetTree->FindWidget(TEXT("SettingsKeep")));
        Resolution = Cast<UComboBoxString>(WidgetTree->FindWidget(TEXT("SettingsResolution")));
        WindowMode = Cast<UComboBoxString>(WidgetTree->FindWidget(TEXT("SettingsWindowMode")));
        Quality = Cast<UComboBoxString>(WidgetTree->FindWidget(TEXT("SettingsQuality")));
        FrameLimit = Cast<UComboBoxString>(WidgetTree->FindWidget(TEXT("SettingsFrameLimit")));
        VSync = Cast<UCheckBox>(WidgetTree->FindWidget(TEXT("SettingsVSync")));
        Master = Cast<USlider>(WidgetTree->FindWidget(TEXT("SettingsMaster")));
        Effects = Cast<USlider>(WidgetTree->FindWidget(TEXT("SettingsEffects")));
        Music = Cast<USlider>(WidgetTree->FindWidget(TEXT("SettingsMusic")));
        if (!MainControls || !Pages || !BindingList || !Status || !Confirmation || !ConfirmationText || !KeepButton ||
            !Resolution || !WindowMode || !Quality || !FrameLimit || !VSync || !Master || !Effects || !Music)
            BuildScreen();
    }
    EnsureLanguagePage();
    BindScreen();
    return Super::RebuildWidget();
}


// Bind the settings controls to their menu callbacks.
void UApexSettingsWidget::BindScreen()
{
    if (auto* B = Cast<UButton>(WidgetTree->FindWidget(TEXT("SettingsControls"))))
        B->OnClicked.AddUniqueDynamic(this, &ThisClass::ControlsClicked);
    if (auto* B = Cast<UButton>(WidgetTree->FindWidget(TEXT("SettingsDisplay"))))
        B->OnClicked.AddUniqueDynamic(this, &ThisClass::DisplayClicked);
    if (auto* B = Cast<UButton>(WidgetTree->FindWidget(TEXT("SettingsAudio"))))
        B->OnClicked.AddUniqueDynamic(this, &ThisClass::AudioClicked);
    if (auto* B = Cast<UButton>(WidgetTree->FindWidget(TEXT("SettingsApply"))))
        B->OnClicked.AddUniqueDynamic(this, &ThisClass::ApplyClicked);
    if (auto* B = Cast<UButton>(WidgetTree->FindWidget(TEXT("SettingsReset"))))
        B->OnClicked.AddUniqueDynamic(this, &ThisClass::ResetClicked);
    if (auto* B = Cast<UButton>(WidgetTree->FindWidget(TEXT("SettingsBack"))))
        B->OnClicked.AddUniqueDynamic(this, &ThisClass::BackClicked);
    if (auto* B = Cast<UButton>(WidgetTree->FindWidget(TEXT("SettingsRevert"))))
        B->OnClicked.AddUniqueDynamic(this, &ThisClass::RevertClicked);
    if (auto* B = Cast<UButton>(WidgetTree->FindWidget(TEXT("SettingsLanguageButton"))))
        B->OnClicked.AddUniqueDynamic(this, &ThisClass::LanguageClicked);
    KeepButton->OnClicked.AddUniqueDynamic(this, &ThisClass::KeepClicked);
    WindowMode->OnSelectionChanged.AddUniqueDynamic(this, &ThisClass::WindowModeChanged);
}


// Create the controls, display and audio pages with the confirmation panel.
void UApexSettingsWidget::BuildScreen()
{
    if (!WidgetTree) WidgetTree = NewObject<UWidgetTree>(this);
    // Keep the root as a canvas so the menu layout can also be inspected in Designer.
    auto* Root = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("ApexSettingsRoot"));
    WidgetTree->RootWidget = Root;
    // Share explicit widget positioning between the main screen and confirmation panel.
    auto Place = [](UCanvasPanel* Canvas, UWidget* Child, float X, float Y, float W, float H)
    {
        auto* CanvasSlot = Canvas->AddChildToCanvas(Child);
        CanvasSlot->SetPosition(FVector2D(X, Y));
        CanvasSlot->SetSize(FVector2D(W, H));
        return CanvasSlot;
    };
    // Stretch the slot between its parent corners while keeping the requested margins.
    auto Stretch = [](UCanvasPanelSlot* CanvasSlot, float Left, float Top, float Right, float Bottom)
    {
        CanvasSlot->SetAnchors(FAnchors(0, 0, 1, 1));
        CanvasSlot->SetOffsets(FMargin(Left, Top, Right, Bottom));
    };
    // Give labels stable names for the saved Designer tree.
    auto Label =
        [&](UCanvasPanel* Canvas, const TCHAR* Name, const TCHAR* Value, float X, float Y, float W, int32 FontSize = 18)
    {
        auto* Item = Text(WidgetTree, Value, FontSize);
        Item->Rename(Name, WidgetTree);
        Place(Canvas, Item, X, Y, W, 40);
        return Item;
    };
    // Create named buttons that BindScreen can find after the tree is loaded.
    auto AddButton = [&](UCanvasPanel* Canvas, const TCHAR* Name, const TCHAR* Value, float X, float Y, float W = 200.f)
    {
        auto* Item = Button(WidgetTree, Value);
        Item->Rename(Name, WidgetTree);
        Place(Canvas, Item, X, Y, W, 46);
        return Item;
    };
    // Stretch the background and main controls to fill the available screen area.
    auto* Background = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("Background"));
    Background->SetBrushColor(FLinearColor(.025f, .025f, .025f, .96f));
    Stretch(Place(Root, Background, 0, 0, 1280, 720), 0, 0, 0, 0);
    MainControls = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("SettingsMainControls"));
    Stretch(Place(Root, MainControls, 0, 0, 1280, 720), 0, 0, 0, 0);
    // Place the title and navigation beside the switchable settings pages.
    Label(MainControls, TEXT("Title"), TEXT("SETTINGS"), 40, 25, 600, 30);
    AddButton(MainControls, TEXT("SettingsControls"), TEXT("Controls"), 40, 110);
    AddButton(MainControls, TEXT("SettingsDisplay"), TEXT("Display"), 40, 175);
    AddButton(MainControls, TEXT("SettingsAudio"), TEXT("Audio"), 40, 240);
    Pages = WidgetTree->ConstructWidget<UWidgetSwitcher>(UWidgetSwitcher::StaticClass(), TEXT("SettingsPages"));
    Stretch(Place(MainControls, Pages, 280, 100, 950, 480), 280, 100, 40, 135);
    auto* Controls = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("ControlsPage"));
    Pages->AddChild(Controls);
    auto* Display = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("DisplayPage"));
    Pages->AddChild(Display);
    auto* Audio = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("AudioPage"));
    Pages->AddChild(Audio);
    // Keep key bindings in a scrollable list so additional actions fit on the page.
    Label(Controls, TEXT("ControlsTitle"), TEXT("Controls"), 0, 0, 700, 24);
    Label(Controls, TEXT("ControlsHint"),
          TEXT("Click a binding, then press a key. Esc cancels. Defaults are on the right."), 0, 45, 900, 14);
    auto* Scroll = WidgetTree->ConstructWidget<UScrollBox>(UScrollBox::StaticClass(), TEXT("KeyBindingsScroll"));
    Stretch(Place(Controls, Scroll, 0, 90, 900, 390), 0, 90, 0, 0);
    BindingList = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("SettingsBindingList"));
    Scroll->AddChild(BindingList);
    Label(Display, TEXT("DisplayTitle"), TEXT("Display"), 0, 0, 700, 24);
    // Align display dropdowns with their captions using the same column positions.
    auto Field = [&](const TCHAR* Name, const TCHAR* Caption, float Y)
    {
        const FString LabelName = FString(Name) + TEXT("Label");
        Label(Display, *LabelName, Caption, 0, Y, 260);
        auto* Item = WidgetTree->ConstructWidget<UComboBoxString>(UComboBoxString::StaticClass(), Name);
        Place(Display, Item, 280, Y, 590, 38);
        return Item;
    };
    Resolution = Field(TEXT("SettingsResolution"), TEXT("Resolution"), 65);
    WindowMode = Field(TEXT("SettingsWindowMode"), TEXT("Window Mode"), 125);
    Quality = Field(TEXT("SettingsQuality"), TEXT("Graphics Quality"), 185);
    FrameLimit = Field(TEXT("SettingsFrameLimit"), TEXT("Frame Rate Limit"), 245);
    VSync = WidgetTree->ConstructWidget<UCheckBox>(UCheckBox::StaticClass(), TEXT("SettingsVSync"));
    VSync->AddChild(Text(WidgetTree, TEXT("Vertical Sync")));
    Place(Display, VSync, 0, 310, 550, 40);
    Label(Display, TEXT("DisplayHint"), TEXT("Confirm display changes within 15 seconds."), 0, 380, 900, 14);
    Label(Audio, TEXT("AudioTitle"), TEXT("Audio"), 0, 0, 700, 24);
    // Use a consistent volume range and layout for master, effects and music.
    auto SoundSlider = [&](const TCHAR* Name, const TCHAR* Caption, float Y)
    {
        const FString LabelName = FString(Name) + TEXT("Label");
        Label(Audio, *LabelName, Caption, 0, Y, 260);
        auto* Item = WidgetTree->ConstructWidget<USlider>(USlider::StaticClass(), Name);
        Item->SetMinValue(0);
        Item->SetMaxValue(1);
        Item->SetStepSize(.01f);
        Place(Audio, Item, 280, Y, 590, 40);
        return Item;
    };
    Master = SoundSlider(TEXT("SettingsMaster"), TEXT("Master Volume"), 75);
    Effects = SoundSlider(TEXT("SettingsEffects"), TEXT("Effects Volume"), 155);
    Music = SoundSlider(TEXT("SettingsMusic"), TEXT("Music Volume"), 235);
    Label(Audio, TEXT("AudioHint"), TEXT("Click Apply to save volume settings."), 0, 320, 900, 14);
    // Anchor the status message and action buttons to the bottom of the screen.
    Status = Label(MainControls, TEXT("SettingsStatus"), TEXT("Click Apply to save your changes."), 40, 590, 1150, 15);
    auto* StatusSlot = Cast<UCanvasPanelSlot>(Status->Slot);
    StatusSlot->SetAnchors(FAnchors(0, 1));
    StatusSlot->SetPosition(FVector2D(40, -115));
    int32 ButtonIndex = 0;
    for (const auto& Pair : TArray<TPair<FString, FString>>{{TEXT("SettingsApply"), TEXT("Apply")},
                                                            {TEXT("SettingsReset"), TEXT("Reset Section")},
                                                            {TEXT("SettingsBack"), TEXT("Back")}})
    {
        auto* Item = AddButton(MainControls, *Pair.Key, *Pair.Value, 40 + 230 * ButtonIndex++, 640, 210);
        auto* CanvasSlot = Cast<UCanvasPanelSlot>(Item->Slot);
        CanvasSlot->SetAnchors(FAnchors(0, 1));
        CanvasSlot->SetPosition(FVector2D(CanvasSlot->GetPosition().X, -65));
    }

    // Display confirmation panel.
    Confirmation = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("SettingsConfirmation"));
    Confirmation->SetBrushColor(FLinearColor(.08f, .08f, .08f));
    auto* ConfirmSlot = Place(Root, Confirmation, 0, 0, 600, 230);
    ConfirmSlot->SetAnchors(FAnchors(.5f, .5f));
    ConfirmSlot->SetAlignment(FVector2D(.5f, .5f));
    // Draw confirmation above the main settings controls.
    ConfirmSlot->SetZOrder(10);
    auto* ConfirmCanvas =
        WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("ConfirmationCanvas"));
    Confirmation->AddChild(ConfirmCanvas);
    ConfirmationText =
        Label(ConfirmCanvas, TEXT("SettingsConfirmationText"), TEXT("Keep these display settings?"), 25, 25, 550, 20);
    KeepButton = AddButton(ConfirmCanvas, TEXT("SettingsKeep"), TEXT("Keep"), 25, 140, 240);
    AddButton(ConfirmCanvas, TEXT("SettingsRevert"), TEXT("Revert"), 300, 140, 240);
    Confirmation->SetVisibility(ESlateVisibility::Collapsed);
    Pages->SetActiveWidgetIndex(0);
}


// Load the settings values and give the menu mouse and keyboard input.
void UApexSettingsWidget::NativeConstruct()
{
    Super::NativeConstruct();
    Settings = GetGameInstance()->GetSubsystem<UApexSettingsSubsystem>();
    LoadValues();
    UGameTranslationsFunctionLibrary::ApplyWidgetTranslations(this);
    RefreshTranslatedOptions();
    if (Settings) Settings->ApplyAudio();
    // Give the menu exclusive input while the player edits settings.
    if (auto* PC = GetOwningPlayer())
    {
        PC->bShowMouseCursor = true;
        PC->SetInputMode(FInputModeUIOnly()
                             .SetWidgetToFocus(TakeWidget())
                             .SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock));
    }
}


// Populate the controls with saved preferences and current display settings.
void UApexSettingsWidget::LoadValues()
{
    LanguageChoice->ClearOptions();
    for (const FString& Name : UGameTranslationsFunctionLibrary::LanguageNames()) LanguageChoice->AddOption(Name);
    const FName Language = Settings && Settings->Preferences() ? Settings->Preferences()->Language : TEXT("EN");
    LanguageChoice->SetSelectedIndex(FMath::Max(0, UGameTranslationsFunctionLibrary::LanguageCodes().IndexOfByKey(Language)));
    // AddOption populates transient Slate data, so rebuild options after loading the saved Designer tree.
    WindowMode->ClearOptions();
    for (const FString& Option :
         TArray<FString>{TEXT("Fullscreen"), TEXT("Borderless (Desktop Resolution)"), TEXT("Windowed")})
        WindowMode->AddOption(Option);
    Quality->ClearOptions();
    for (const FString& Option : TArray<FString>{TEXT("Low"), TEXT("Medium"), TEXT("High")}) Quality->AddOption(Option);
    FrameLimit->ClearOptions();
    for (float Limit : Limits)
        FrameLimit->AddOption(Limit == 0.f ? TEXT("Unlimited") : FString::FromInt(FMath::RoundToInt(Limit)));
    if (Settings && Settings->Preferences())
    {
        // Edit a local draft so changes remain unsaved until Apply is pressed.
        DraftOverrides = Settings->Preferences()->KeyOverrides;
        DraftBindings = Settings->GetBindings();
        PopulateBindings();
        Master->SetValue(Settings->Preferences()->MasterVolume);
        Effects->SetValue(Settings->Preferences()->EffectsVolume);
        Music->SetValue(Settings->Preferences()->MusicVolume);
    }
    auto* GUS = GEngine->GetGameUserSettings();
    Resolutions.Reset();
    // Use reported display modes, with common resolutions as a fallback.
    UKismetSystemLibrary::GetSupportedFullscreenResolutions(Resolutions);
    if (Resolutions.IsEmpty())
        Resolutions = {FIntPoint(1280, 720), FIntPoint(1600, 900), FIntPoint(1920, 1080), FIntPoint(2560, 1440)};
    const FIntPoint Current = GUS->GetScreenResolution();
    // Include the current mode before filtering and sorting the dropdown entries.
    Resolutions.AddUnique(Current);
    Resolutions.RemoveAll([](FIntPoint Size) { return Size.X < 640 || Size.Y < 480; });
    Resolutions.Sort([](FIntPoint A, FIntPoint B) { return A.X == B.X ? A.Y < B.Y : A.X < B.X; });
    Resolution->ClearOptions();
    for (FIntPoint Size : Resolutions) Resolution->AddOption(FString::Printf(TEXT("%d × %d"), Size.X, Size.Y));
    Resolution->SetSelectedIndex(FMath::Max(0, Resolutions.IndexOfByKey(Current)));
    WindowMode->SetSelectedIndex(static_cast<int32>(GUS->GetFullscreenMode()));
    Resolution->SetIsEnabled(WindowMode->GetSelectedIndex() != 1);
    const int32 Level = GUS->GetOverallScalabilityLevel();
    // Map the current scalability level to the available Low, Medium and High choices.
    Quality->SetSelectedIndex(Level < 0 ? 2 : FMath::Clamp(Level, 0, 2));
    VSync->SetIsChecked(GUS->IsVSyncEnabled());
    int32 LimitIndex = INDEX_NONE;
    for (int32 I = 0; I < Limits.Num(); ++I)
        if (FMath::IsNearlyEqual(Limits[I], GUS->GetFrameRateLimit())) LimitIndex = I;
    if (LimitIndex == INDEX_NONE)
    {
        // Preserve a frame limit that does not match any of the predefined choices.
        FrameLimit->AddOption(FString::Printf(TEXT("Current: %.0f"), GUS->GetFrameRateLimit()));
        LimitIndex = Limits.Num();
    }
    FrameLimit->SetSelectedIndex(LimitIndex);
}


// Rebuild the visible rows from the draft control bindings.
void UApexSettingsWidget::PopulateBindings()
{
    BindingList->ClearChildren();
    BindingRows.Reset();
    for (int32 I = 0; I < DraftBindings.Num(); ++I)
    {
        auto* Row = CreateWidget<UApexKeyBindingRow>(this, UApexKeyBindingRow::StaticClass());
        Row->Configure(this, I, DraftBindings[I]);
        BindingList->AddChildToVerticalBox(Row)->SetPadding(FMargin(0, 0, 0, 9));
        BindingRows.Add(Row);
    }
}


// Validate a new key before updating the draft binding and its row.
void UApexSettingsWidget::ChangeBinding(int32 Index, FKey NewKey)
{
    if (!DraftBindings.IsValidIndex(Index) || !Settings) return;
    const auto& Binding = DraftBindings[Index];
    // Validate a copy before accepting a new key into the draft.
    auto Candidate = DraftOverrides;
    // Returning to the default key removes the need for a saved override.
    if (NewKey == Binding.DefaultKey)
        Candidate.Remove(Binding.Id);
    else
        Candidate.Add(Binding.Id, NewKey);
    FText Error;
    if (!Settings->ValidateOverrides(Candidate, Error))
    {
        SetStatus(Error.ToString(), true);
        // Restore the previous displayed key when the requested assignment is rejected.
        BindingRows[Index]->RefreshKey(Binding.CurrentKey);
        return;
    }
    DraftOverrides = MoveTemp(Candidate);
    DraftBindings[Index].CurrentKey = NewKey;
    BindingRows[Index]->RefreshKey(NewKey);
    SetStatus(TEXT("Click Apply to save your bindings."));
}


// Show a settings message with the appropriate status colour.
void UApexSettingsWidget::SetStatus(const FString& Message, bool bError)
{
    Status->SetText(UGameTranslationsFunctionLibrary::TranslateString(Message));
    Status->SetColorAndOpacity(bError ? FLinearColor(1.f, .35f, .25f) : FLinearColor(.6f, .9f, .7f));
}


// Show the controls page.
void UApexSettingsWidget::ControlsClicked()
{
    Pages->SetActiveWidgetIndex(0);
}


// Show the display page.
void UApexSettingsWidget::DisplayClicked()
{
    Pages->SetActiveWidgetIndex(1);
}


// Show the audio page.
void UApexSettingsWidget::AudioClicked()
{
    Pages->SetActiveWidgetIndex(2);
}


// Enable resolution selection only outside borderless mode.
void UApexSettingsWidget::WindowModeChanged(FString, ESelectInfo::Type)
{
    Resolution->SetIsEnabled(WindowMode->GetSelectedIndex() != 1);
}


// Validate the draft settings and request confirmation for display changes.
void UApexSettingsWidget::ApplyClicked()
{
    if (!Settings || bPendingVideo) return;
    FText Error;
    if (!Settings->ValidateOverrides(DraftOverrides, Error))
    {
        SetStatus(Error.ToString(), true);
        return;
    }
    auto* GUS = GEngine->GetGameUserSettings();
    // Capture the current display mode before temporarily applying the requested one.
    PreviousResolution = GUS->GetScreenResolution();
    PreviousWindowMode = static_cast<int32>(GUS->GetFullscreenMode());
    const int32 ResIndex = Resolution->GetSelectedIndex();
    const FIntPoint NewRes = Resolutions.IsValidIndex(ResIndex) ? Resolutions[ResIndex] : PreviousResolution;
    const int32 Mode = FMath::Clamp(WindowMode->GetSelectedIndex(), 0, 2);
    // Borderless mode uses the desktop resolution, so its resolution dropdown is ignored.
    if (Mode != PreviousWindowMode || (Mode != 1 && NewRes != PreviousResolution))
    {
        bPendingVideo = true;
        ConfirmationSeconds = 15;
        // Prevent further edits while the player decides whether to keep the display change.
        MainControls->SetIsEnabled(false);
        Confirmation->SetVisibility(ESlateVisibility::Visible);
        ConfirmationText->SetText(FText::Format(UGameTranslationsFunctionLibrary::TranslateString(TEXT("Keep these display settings? Reverting in {0} seconds.")), FText::AsNumber(15)));
        GUS->SetScreenResolution(NewRes);
        GUS->SetFullscreenMode(static_cast<EWindowMode::Type>(Mode));
        GUS->ApplyResolutionSettings(false);
        // Automatically restore the previous mode if the player cannot confirm the new one.
        StartConfirmationTimer();
        KeepButton->SetKeyboardFocus();
    }
    else
        CommitSettings();
}


// Save control, audio and display preferences.
bool UApexSettingsWidget::CommitSettings()
{
    if (!Settings ||
        !Settings->SavePreferences(DraftOverrides, Master->GetValue(), Effects->GetValue(), Music->GetValue(),
            UGameTranslationsFunctionLibrary::LanguageCodes()[FMath::Clamp(LanguageChoice->GetSelectedIndex(), 0, 11)]))
    {
        SetStatus(TEXT("Could not save settings."), true);
        return false;
    }
    auto* GUS = GEngine->GetGameUserSettings();
    // Apply one of the three quality presets exposed by the updated menu.
    GUS->SetOverallScalabilityLevel(FMath::Clamp(Quality->GetSelectedIndex(), 0, 2));
    GUS->SetVSyncEnabled(VSync->IsChecked());
    if (Limits.IsValidIndex(FrameLimit->GetSelectedIndex()))
        GUS->SetFrameRateLimit(Limits[FrameLimit->GetSelectedIndex()]);
    // Confirm the accepted video mode and persist the remaining display options.
    GUS->ConfirmVideoMode();
    GUS->ApplyNonResolutionSettings();
    GUS->SaveSettings();
    UGameTranslationsFunctionLibrary::RefreshOpenWidgets(this);
    RefreshTranslatedOptions();
    SetStatus(TEXT("Settings saved."));
    return true;
}


// Save the confirmed display mode and close the confirmation panel.
void UApexSettingsWidget::KeepClicked()
{
    if (!bPendingVideo) return;
    if (!CommitSettings())
    {
        RevertClicked();
        return;
    }
    FTSTicker::GetCoreTicker().RemoveTicker(ConfirmationTimer);
    ConfirmationTimer.Reset();
    bPendingVideo = false;
    Confirmation->SetVisibility(ESlateVisibility::Collapsed);
    MainControls->SetIsEnabled(true);
    SetKeyboardFocus();
}


// Restore the previous display mode and close the confirmation panel.
void UApexSettingsWidget::RevertClicked()
{
    if (!bPendingVideo) return;
    FTSTicker::GetCoreTicker().RemoveTicker(ConfirmationTimer);
    ConfirmationTimer.Reset();
    auto* GUS = GEngine->GetGameUserSettings();
    GUS->SetScreenResolution(PreviousResolution);
    GUS->SetFullscreenMode(static_cast<EWindowMode::Type>(PreviousWindowMode));
    GUS->ApplyResolutionSettings(false);
    bPendingVideo = false;
    Confirmation->SetVisibility(ESlateVisibility::Collapsed);
    MainControls->SetIsEnabled(true);
    // Keep the visible dropdown selections in sync with the restored display mode.
    WindowMode->SetSelectedIndex(PreviousWindowMode);
    Resolution->SetSelectedIndex(FMath::Max(0, Resolutions.IndexOfByKey(PreviousResolution)));
    SetStatus(TEXT("Previous display settings restored."));
    SetKeyboardFocus();
}


// CoreTicker использует время приложения и продолжает работать при паузе мира.
void UApexSettingsWidget::StartConfirmationTimer()
{
    FTSTicker::GetCoreTicker().RemoveTicker(ConfirmationTimer);
    ConfirmationTimer=FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateWeakLambda(this,[this](float)
    {
        if (!bPendingVideo) return false;
        ConfirmationTick();
        return bPendingVideo;
    }),1.f);
}

// Update the countdown and revert display changes when time runs out.
void UApexSettingsWidget::ConfirmationTick()
{
    if (--ConfirmationSeconds <= 0)
    {
        RevertClicked();
        return;
    }
    ConfirmationText->SetText(FText::Format(UGameTranslationsFunctionLibrary::TranslateString(TEXT("Keep these display settings? Reverting in {0} seconds.")), FText::AsNumber(ConfirmationSeconds)));
}


// Restore the active page defaults without saving them yet.
void UApexSettingsWidget::ResetClicked()
{
    // Reset only the active page; the player still needs to Apply these changes.
    switch (Pages->GetActiveWidgetIndex())
    {
    case 0:
        DraftOverrides.Reset();
        for (auto& Binding : DraftBindings) Binding.CurrentKey = Binding.DefaultKey;
        PopulateBindings();
        break;
    case 1:
        WindowMode->SetSelectedIndex(1);
        Quality->SetSelectedIndex(2);
        VSync->SetIsChecked(false);
        FrameLimit->SetSelectedIndex(0);
        break;
    case 3:
        LanguageChoice->SetSelectedIndex(0);
        break;
    case 2:
        Master->SetValue(1.f);
        Effects->SetValue(1.f);
        Music->SetValue(1.f);
        break;
    }
    SetStatus(TEXT("Section reset. Click Apply to save."));
}


// Из Blueprint паузы достаточно вызвать этот узел с Self и классом WBP_Settings3.
UApexSettingsWidget* UApexSettingsWidget::OpenFromPause(UUserWidget* PauseMenu,TSubclassOf<UApexSettingsWidget> SettingsClass)
{
    if (!IsValid(PauseMenu) || !SettingsClass) return nullptr;
    APlayerController* PC=PauseMenu->GetOwningPlayer();
    if (!PC) return nullptr;
    auto* Screen=CreateWidget<UApexSettingsWidget>(PC,SettingsClass);
    if (!Screen) return nullptr;
    Screen->ReturnMenu=PauseMenu;
    Screen->AddToViewport(200);
    if (!Screen->IsInViewport()) return nullptr;
    PauseMenu->SetVisibility(ESlateVisibility::Collapsed);
    PC->FlushPressedKeys();
    return Screen;
}

// Resolve pending display changes, then return to the originating menu.
void UApexSettingsWidget::BackClicked()
{
    if (bPendingVideo)
    {
        RevertClicked();
        return;
    }
    if (IsValid(ReturnMenu) && ReturnMenu->GetWorld()==GetWorld())
    {
        // Возвращаем тот же экземпляр паузы. Игра остаётся на паузе до Resume.
        UUserWidget* Menu=ReturnMenu;
        ReturnMenu=nullptr;
        if (!Menu->IsInViewport()) Menu->AddToViewport(100);
        Menu->SetVisibility(ESlateVisibility::Visible);
        Menu->SetIsFocusable(true);
        if (auto* PC=GetOwningPlayer())
        {
            PC->bShowMouseCursor=true;
            PC->SetInputMode(FInputModeUIOnly().SetWidgetToFocus(Menu->TakeWidget()).SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock));
            PC->FlushPressedKeys();
        }
        RemoveFromParent();
        return;
    }
    if (!MainMenuClass)
    {
        SetStatus(TEXT("Main menu class is not assigned."), true);
        return;
    }
    UUserWidget* Menu = CreateWidget<UUserWidget>(GetOwningPlayer(), MainMenuClass);
    if (!Menu)
    {
        SetStatus(TEXT("Could not open the main menu."), true);
        return;
    }
    // Create and show the destination menu before removing this settings screen.
    Menu->AddToViewport();
    RemoveFromParent();
}


// Escape returns to the menu that opened settings.
FReply UApexSettingsWidget::NativeOnKeyDown(const FGeometry& Geometry, const FKeyEvent& Event)
{
    if (Event.GetKey() == EKeys::Escape)
    {
        BackClicked();
        return FReply::Handled();
    }
    return Super::NativeOnKeyDown(Geometry, Event);
}


// Revert unconfirmed display changes and clear the confirmation timer.
void UApexSettingsWidget::NativeDestruct()
{
    // Closing the widget must not leave an unconfirmed display mode active.
    if (bPendingVideo) RevertClicked();
    FTSTicker::GetCoreTicker().RemoveTicker(ConfirmationTimer);
    ConfirmationTimer.Reset();
    Super::NativeDestruct();
}


// Add only the missing language page; keep the existing Designer layout.
void UApexSettingsWidget::EnsureLanguagePage()
{
    if (!WidgetTree || !MainControls || !Pages) return;
    LanguageChoice = Cast<UComboBoxString>(WidgetTree->FindWidget(TEXT("SettingsLanguage")));
    if (LanguageChoice) return;
    auto* LanguageButton = Button(WidgetTree, TEXT("Language"));
    LanguageButton->Rename(TEXT("SettingsLanguageButton"), WidgetTree);
    auto* LanguageSlot = MainControls->AddChildToCanvas(LanguageButton);
    LanguageSlot->SetPosition(FVector2D(40, 305));
    LanguageSlot->SetSize(FVector2D(200, 46));
    auto* Page = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("LanguagePage"));
    Pages->AddChild(Page);
    Page->AddChildToVerticalBox(Text(WidgetTree, TEXT("Language"), 24))->SetPadding(FMargin(0, 0, 0, 25));
    LanguageChoice = WidgetTree->ConstructWidget<UComboBoxString>(UComboBoxString::StaticClass(), TEXT("SettingsLanguage"));
    Page->AddChildToVerticalBox(LanguageChoice)->SetPadding(FMargin(0, 0, 30, 20));
    Page->AddChildToVerticalBox(Text(WidgetTree, TEXT("Click Apply to save your language."), 16));
}


void UApexSettingsWidget::LanguageClicked()
{
    Pages->SetActiveWidgetIndex(3);
}


// String dropdowns do not update their stored captions when the language changes.
void UApexSettingsWidget::RefreshTranslatedOptions()
{
    auto Update = [](UComboBoxString* ComboBox, const TArray<FString>& Sources)
    {
        const int32 Index = ComboBox->GetSelectedIndex();
        ComboBox->ClearOptions();
        for (const FString& Source : Sources)
            ComboBox->AddOption(UGameTranslationsFunctionLibrary::TranslateString(Source).ToString());
        ComboBox->SetSelectedIndex(Index);
    };
    Update(WindowMode, {TEXT("Fullscreen"), TEXT("Borderless (Desktop Resolution)"), TEXT("Windowed")});
    Update(Quality, {TEXT("Low"), TEXT("Medium"), TEXT("High")});
    TArray<FString> RateOptions;
    for (float Limit : Limits)
        RateOptions.Add(Limit == 0.f ? UGameTranslationsFunctionLibrary::TranslateString(TEXT("Unlimited")).ToString() : FString::FromInt(FMath::RoundToInt(Limit)));
    if (FrameLimit->GetOptionCount() > Limits.Num())
        RateOptions.Add(FText::Format(UGameTranslationsFunctionLibrary::TranslateString(TEXT("Current: {0}")), FText::AsNumber(FMath::RoundToInt(GEngine->GetGameUserSettings()->GetFrameRateLimit()))).ToString());
    Update(FrameLimit, RateOptions);
}
