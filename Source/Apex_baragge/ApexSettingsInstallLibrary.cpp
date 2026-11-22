#include "ApexSettingsInstallLibrary.h"
#include "ApexSettingsWidget.h"
#if WITH_EDITOR
#include "WidgetBlueprint.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Widget.h"
#include "Components/TextBlock.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "EdGraph/EdGraph.h"
#include "EdGraph/EdGraphNode.h"
#include "UObject/UnrealType.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Sound/SoundClass.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#endif

// Describe the widget hierarchy and canvas layout for editor inspection.
FString UApexSettingsInstallLibrary::InspectSettings(UBlueprint* Blueprint)
{
    // Collect a readable hierarchy report without modifying the Blueprint.
    FString Result;
#if WITH_EDITOR
    auto* BP = Cast<UWidgetBlueprint>(Blueprint);
    if (!BP || !BP->WidgetTree) return TEXT("Missing WidgetTree");
    Result += BP->WidgetTree->GetPathName() + TEXT("\n");
    // Visit each widget and include its parent in the hierarchy report.
    BP->WidgetTree->ForEachWidget(
        [&Result](UWidget* Widget)
        {
            Result += Widget->GetName() + TEXT(" : ") + Widget->GetClass()->GetName();
            if (auto* Parent = Widget->GetParent()) Result += TEXT(" parent=") + Parent->GetName();
            // Include canvas coordinates to help inspect the updated menu layout.
            if (auto* CanvasSlot = Cast<UCanvasPanelSlot>(Widget->Slot))
                Result += TEXT(" pos=") + CanvasSlot->GetPosition().ToString() + TEXT(" size=") +
                          CanvasSlot->GetSize().ToString();
            Result += TEXT("\n");
        });
#endif
    return Result;
}


// Replace matching text labels in the settings Widget Blueprint.
bool UApexSettingsInstallLibrary::TranslateSettings(UBlueprint* Blueprint, const TMap<FString, FString>& Labels)
{
#if WITH_EDITOR
    auto* BP = Cast<UWidgetBlueprint>(Blueprint);
    if (!BP || !BP->WidgetTree) return false;
    BP->Modify();
    // Replace exact label matches and leave all other widget text unchanged.
    BP->WidgetTree->ForEachWidget(
        [&Labels](UWidget* Widget)
        {
            if (auto* Label = Cast<UTextBlock>(Widget))
                if (const FString* Translation = Labels.Find(Label->GetText().ToString()))
                {
                    Label->Modify();
                    Label->SetText(FText::FromString(*Translation));
                }
        });
    FBlueprintEditorUtils::MarkBlueprintAsModified(BP);
    FKismetEditorUtilities::CompileBlueprint(BP);
    BP->MarkPackageDirty();
    return BP->Status != BS_Error;
#else
    return false;
#endif
}


// Build the settings Widget Blueprint and prepare its audio classes.
bool UApexSettingsInstallLibrary::InstallSettings(UBlueprint* Blueprint, TSubclassOf<UUserWidget> MainMenuClass)
{
#if WITH_EDITOR
    auto* BP = Cast<UWidgetBlueprint>(Blueprint);
    if (!BP || !MainMenuClass) return false;
    // Load old exports before replacing the tree; lazy loading must not restore old containers into it.
    BP->GetOutermost()->FullyLoad();
    UBlueprint::ForceLoadMembers(BP->WidgetTree, BP);
    BP->Modify();
    // Remove the old Blueprint logic before switching to the native settings implementation.
    TArray<UEdGraph*> Graphs;
    BP->GetAllGraphs(Graphs);
    for (auto* Graph : Graphs)
    {
        // Copy the node list because removing nodes also changes the graph array.
        const auto Nodes = Graph->Nodes;
        for (UEdGraphNode* Node : Nodes) FBlueprintEditorUtils::RemoveNode(BP, Node, true);
    }
    BP->ParentClass = UApexSettingsWidget::StaticClass();
    // Build a temporary screen to use as the new Designer widget tree.
    auto* Preview = NewObject<UApexSettingsWidget>(GetTransientPackage());
    Preview->WidgetTree = NewObject<UWidgetTree>(Preview, TEXT("WidgetTree"));
    Preview->BuildScreen();
    Preview->WidgetTree->ForEachWidget(
        [](UWidget* Widget)
        {
            // Clear preview bindings so runtime callbacks target the live menu instance.
            Widget->bIsVariable = false;
            for (TFieldIterator<FMulticastInlineDelegateProperty> It(Widget->GetClass()); It; ++It)
                It->ContainerPtrToValuePtr<FMulticastScriptDelegate>(Widget)->Clear();
        });
    // Move the old tree aside before duplicating the replacement under the same name.
    if (BP->WidgetTree)
        BP->WidgetTree->Rename(nullptr, GetTransientPackage(), REN_DontCreateRedirectors | REN_NonTransactional);
    BP->WidgetTree = DuplicateObject<UWidgetTree>(Preview->WidgetTree, BP, TEXT("WidgetTree"));
    // Refresh widget identifiers for the replacement Designer tree.
    BP->WidgetVariableNameToGuidMap.Reset();
    BP->WidgetTree->ForEachWidget([BP](UWidget* Widget)
                                  { BP->WidgetVariableNameToGuidMap.Add(Widget->GetFName(), FGuid::NewGuid()); });
    // Compile the new parent and tree before accessing the generated class defaults.
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(BP);
    FKismetEditorUtilities::CompileBlueprint(BP);
    if (BP->Status == BS_Error) return false;
    // Verify that compilation preserved the expected root and main controls canvas.
    auto* CanvasRoot = Cast<UCanvasPanel>(BP->WidgetTree->RootWidget);
    auto* MainCanvas = Cast<UCanvasPanel>(BP->WidgetTree->FindWidget(TEXT("SettingsMainControls")));
    if (!CanvasRoot || !MainCanvas || MainCanvas->GetParent() != CanvasRoot) return false;
    auto* Defaults = Cast<UApexSettingsWidget>(BP->GeneratedClass->GetDefaultObject());
    if (!Defaults) return false;
    Defaults->MainMenuClass = MainMenuClass;
    BP->MarkPackageDirty();

    // Reuse existing sound classes or create missing assets in the menu audio folder.
    auto MakeClass = [](const TCHAR* Name)
    {
        const FString PackageName = FString(TEXT("/Game/MainMenuLevel/Audio/")) + Name;
        USoundClass* Class = LoadObject<USoundClass>(nullptr, *(PackageName + TEXT(".") + Name));
        if (!Class)
        {
            UPackage* Package = CreatePackage(*PackageName);
            Class = NewObject<USoundClass>(Package, Name, RF_Public | RF_Standalone | RF_Transactional);
            FAssetRegistryModule::AssetCreated(Class);
        }
        Class->Modify();
        Class->MarkPackageDirty();
        return Class;
    };
    auto* Master = MakeClass(TEXT("SC_ApexMaster"));
    auto* Effects = MakeClass(TEXT("SC_ApexEffects"));
    auto* Music = MakeClass(TEXT("SC_ApexMusic"));
    // Route effects and music through the master class for overall volume control.
    Effects->SetParentClass(Master);
    Music->SetParentClass(Master);
    return true;
#else
    return false;
#endif
}
