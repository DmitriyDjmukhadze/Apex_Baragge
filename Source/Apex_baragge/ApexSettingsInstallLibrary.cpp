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
#include "EdGraphSchema_K2.h"
#include "K2Node_FunctionEntry.h"
#include "K2Node_FunctionResult.h"
#include "K2Node_CallFunction.h"
#include "K2Node_IfThenElse.h"
#include "Kismet/KismetInputLibrary.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Blueprint/UserWidget.h"
#endif

FString UApexSettingsInstallLibrary::InspectPauseEscape(UBlueprint* Blueprint)
{
    FString Report;
#if WITH_EDITOR
    TArray<UEdGraph*> Graphs; Blueprint->GetAllGraphs(Graphs);
    for (auto* Graph:Graphs)
    {
        Report+=TEXT("GRAPH ")+Graph->GetName()+TEXT("\n");
        for (UEdGraphNode* Node:Graph->Nodes)
        {
            Report+=TEXT("  ")+Node->GetClass()->GetName();
            if (auto* Call=Cast<UK2Node_CallFunction>(Node)) Report+=TEXT(" ")+Call->FunctionReference.GetMemberName().ToString();
            Report+=TEXT("\n");
            for (auto* Pin:Node->Pins)
            {
                Report+=TEXT("    ")+Pin->PinName.ToString()+TEXT(" default=")+Pin->DefaultValue;
                for (auto* Link:Pin->LinkedTo) Report+=TEXT(" -> ")+Link->GetOwningNode()->GetName()+TEXT(".")+Link->PinName.ToString();
                Report+=TEXT("\n");
            }
        }
    }
#endif
    return Report;
}

bool UApexSettingsInstallLibrary::BuildPauseEscape(UBlueprint* Blueprint)
{
#if WITH_EDITOR
    if (!Blueprint) return false;
    Blueprint->GetOutermost()->FullyLoad();
    TArray<UEdGraph*> Graphs; Blueprint->GetAllGraphs(Graphs);
    UEdGraph* Graph=nullptr;
    bool bHasResume=false;
    for (auto* Candidate:Graphs)
    {
        if (Candidate->GetFName()==TEXT("OnKeyDown")) Graph=Candidate;
        if (Candidate->GetFName()==TEXT("ResumeGame")) bHasResume=true;
    }
    if (!Graph || !bHasResume) return false;
    UK2Node_FunctionEntry* Entry=nullptr;
    TArray<UK2Node_FunctionResult*> Results;
    for (UEdGraphNode* Node:Graph->Nodes)
    {
        if (auto* Item=Cast<UK2Node_FunctionEntry>(Node)) Entry=Item;
        if (auto* Item=Cast<UK2Node_FunctionResult>(Node)) Results.Add(Item);
    }
    if (!Entry) return false;
    Blueprint->Modify(); Graph->Modify();
    const auto OldNodes=Graph->Nodes;
    for (UEdGraphNode* Node:OldNodes)
    {
        Node->BreakAllNodeLinks();
        if (Node!=Entry && !Cast<UK2Node_FunctionResult>(Node)) FBlueprintEditorUtils::RemoveNode(Blueprint,Node,true);
    }
    while (Results.Num()<2)
    {
        auto* Result=NewObject<UK2Node_FunctionResult>(Graph);
        Result->FunctionReference=Entry->FunctionReference;
        Graph->AddNode(Result,false,false); Result->CreateNewGuid(); Result->AllocateDefaultPins();
        Results.Add(Result);
    }
    while (Results.Num()>2) {auto* Result=Results.Pop(); FBlueprintEditorUtils::RemoveNode(Blueprint,Result,true);}
    const auto* Schema=GetDefault<UEdGraphSchema_K2>();
    auto Call=[&](UClass* Owner,const TCHAR* Function,int32 X,int32 Y)
    {
        UFunction* Signature=Owner->FindFunctionByName(Function);
        if (!Signature) return static_cast<UK2Node_CallFunction*>(nullptr);
        auto* Node=NewObject<UK2Node_CallFunction>(Graph);
        Node->SetFromFunction(Signature); Graph->AddNode(Node,false,false); Node->CreateNewGuid(); Node->AllocateDefaultPins();
        Node->NodePosX=X; Node->NodePosY=Y; return Node;
    };
    auto* Key=Call(UKismetInputLibrary::StaticClass(),TEXT("GetKey"),0,200);
    auto* Equal=Call(UKismetInputLibrary::StaticClass(),TEXT("EqualEqual_KeyKey"),260,200);
    auto* Handled=Call(UWidgetBlueprintLibrary::StaticClass(),TEXT("Handled"),800,150);
    auto* Unhandled=Call(UWidgetBlueprintLibrary::StaticClass(),TEXT("Unhandled"),800,390);
    if (!Key || !Equal || !Handled || !Unhandled) return false;
    auto* Resume=NewObject<UK2Node_CallFunction>(Graph);
    Resume->FunctionReference.SetSelfMember(TEXT("ResumeGame"));
    Graph->AddNode(Resume,false,false); Resume->CreateNewGuid(); Resume->AllocateDefaultPins(); Resume->NodePosX=800; Resume->NodePosY=0;
    auto* Branch=NewObject<UK2Node_IfThenElse>(Graph);
    Graph->AddNode(Branch,false,false); Branch->CreateNewGuid(); Branch->AllocateDefaultPins(); Branch->NodePosX=520; Branch->NodePosY=0;
    Branch->NodeComment=TEXT("Escape closes pause. Other keys remain unhandled."); Branch->bCommentBubbleVisible=true;
    Entry->NodePosX=0; Entry->NodePosY=0;
    Results[0]->NodePosX=1100; Results[0]->NodePosY=0;
    Results[1]->NodePosX=1100; Results[1]->NodePosY=300;
    FString KeyDefault; const FKey EscapeKey=EKeys::Escape;
    TBaseStructure<FKey>::Get()->ExportText(KeyDefault,&EscapeKey,nullptr,nullptr,PPF_None,nullptr);
    if (!Equal->FindPin(TEXT("B"))) return false;
    Schema->TrySetDefaultValue(*Equal->FindPin(TEXT("B")),KeyDefault);
    auto Connect=[&](UEdGraphPin* A,UEdGraphPin* B) {return A && B && Schema->TryCreateConnection(A,B);};
    bool bOK=Connect(Entry->FindPin(UEdGraphSchema_K2::PN_Then),Branch->FindPin(UEdGraphSchema_K2::PN_Execute));
    bOK&=Connect(Branch->FindPin(UEdGraphSchema_K2::PN_Then),Resume->FindPin(UEdGraphSchema_K2::PN_Execute));
    bOK&=Connect(Resume->FindPin(UEdGraphSchema_K2::PN_Then),Results[0]->FindPin(UEdGraphSchema_K2::PN_Execute));
    bOK&=Connect(Branch->GetElsePin(),Results[1]->FindPin(UEdGraphSchema_K2::PN_Execute));
    bOK&=Connect(Entry->FindPin(TEXT("InKeyEvent")),Key->FindPin(TEXT("Input")));
    bOK&=Connect(Key->FindPin(UEdGraphSchema_K2::PN_ReturnValue),Equal->FindPin(TEXT("A")));
    bOK&=Connect(Equal->FindPin(UEdGraphSchema_K2::PN_ReturnValue),Branch->GetConditionPin());
    bOK&=Connect(Handled->FindPin(UEdGraphSchema_K2::PN_ReturnValue),Results[0]->FindPin(UEdGraphSchema_K2::PN_ReturnValue));
    bOK&=Connect(Unhandled->FindPin(UEdGraphSchema_K2::PN_ReturnValue),Results[1]->FindPin(UEdGraphSchema_K2::PN_ReturnValue));
    if (!bOK) return false;
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);
    FKismetEditorUtilities::CompileBlueprint(Blueprint);
    if (Blueprint->Status==BS_Error) return false;
    if (auto* Defaults=Cast<UUserWidget>(Blueprint->GeneratedClass->GetDefaultObject())) Defaults->SetIsFocusable(true);
    Blueprint->MarkPackageDirty();
    return true;
#else
    return false;
#endif
}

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
