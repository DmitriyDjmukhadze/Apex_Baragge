#include "GameTranslationsFunctionLibrary.h"

#if WITH_EDITOR
#include "GameTranslationWidget.h"
#include "ApexSettingsWidget.h"
#include "WidgetBlueprint.h"
#include "Blueprint/WidgetTree.h"
#include "Components/TextBlock.h"
#include "Components/CanvasPanel.h"
#include "Components/WidgetSwitcher.h"
#include "EdGraphSchema_K2.h"
#include "K2Node_CallFunction.h"
#include "K2Node_FunctionResult.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "UObject/UObjectHash.h"
#include "UObject/UnrealType.h"

namespace
{
    bool IsGameLabel(const FString& Text)
    {
        if (Text.Len() < 2) return false;
        for (TCHAR Character : Text) if (FChar::IsAlpha(Character)) return true;
        return false;
    }

    void GatherGameText(FProperty* Property, void* Address, TSet<FString>& Sources)
    {
        if (Property->HasAnyPropertyFlags(CPF_Transient | CPF_EditorOnly)) return;
        if (auto* TextProperty = CastField<FTextProperty>(Property))
        {
            const FString Text = TextProperty->GetPropertyValue(Address).ToString();
            if (IsGameLabel(Text)) Sources.Add(Text.Replace(TEXT("\r"), TEXT("")));
        }
        else if (auto* StructProperty = CastField<FStructProperty>(Property))
        {
            for (TFieldIterator<FProperty> It(StructProperty->Struct); It; ++It)
                GatherGameText(*It, It->ContainerPtrToValuePtr<void>(Address), Sources);
        }
        else if (auto* ArrayProperty = CastField<FArrayProperty>(Property))
        {
            FScriptArrayHelper Array(ArrayProperty, Address);
            for (int32 Index = 0; Index < Array.Num(); ++Index)
                GatherGameText(ArrayProperty->Inner, Array.GetRawPtr(Index), Sources);
        }
    }
}
#endif


// Add translation only at UI text inputs; leave gameplay execution chains intact.
TArray<FString> UGameTranslationsFunctionLibrary::PrepareWidgetBlueprint(UBlueprint* Blueprint, bool bApply)
{
    TSet<FString> Sources;
#if WITH_EDITOR
    if (!Blueprint) return {};
    Blueprint->GetOutermost()->FullyLoad();
    ForEachObjectWithOuter(Blueprint->GetOutermost(), [&](UObject* Object)
    {
        if (!Object->IsA<UWidget>() && !Object->HasAnyFlags(RF_ClassDefaultObject)) return;
        for (TFieldIterator<FProperty> It(Object->GetClass()); It; ++It)
            GatherGameText(*It, It->ContainerPtrToValuePtr<void>(Object), Sources);
        if (bApply)
            if (auto* Label = Cast<UTextBlock>(Object))
            {
                if (IsGameLabel(Label->GetText().ToString())) Label->SetAutoWrapText(true);
                if (Label->GetFName() == TEXT("TXT_Reason")) Label->SetWrapTextAt(650.f);
            }
    }, true);

    TArray<UEdGraph*> Graphs;
    Blueprint->GetAllGraphs(Graphs);
    const auto* Schema = GetDefault<UEdGraphSchema_K2>();
    bool bConnectionsValid = true;
    for (UEdGraph* Graph : Graphs)
    {
        const auto Nodes = Graph->Nodes;
        for (UEdGraphNode* Node : Nodes)
        {
            auto* Call = Cast<UK2Node_CallFunction>(Node);
            if (Call && Call->FunctionReference.GetMemberName() == TEXT("TranslationIndex"))
            {
                // Remove the temporary EN test in a screen's refresh graph.
                if (bApply && Cast<UWidgetBlueprint>(Blueprint))
                {
                    auto* In = Call->FindPin(UEdGraphSchema_K2::PN_Execute);
                    auto* Out = Call->FindPin(UEdGraphSchema_K2::PN_Then);
                    const auto Previous = In->LinkedTo;
                    const auto Next = Out->LinkedTo;
                    Call->BreakAllNodeLinks();
                    for (auto* A : Previous)
                        for (auto* B : Next) bConnectionsValid &= Schema->TryCreateConnection(A, B);
                    FBlueprintEditorUtils::RemoveNode(Blueprint, Call, true);
                }
                continue;
            }
            if (Call && Call->FunctionReference.GetMemberParentClass() == StaticClass()) continue;
            const auto Pins = Node->Pins;
            for (UEdGraphPin* Pin : Pins)
            {
                if (Pin->Direction != EGPD_Input || Pin->PinType.PinCategory != UEdGraphSchema_K2::PC_Text) continue;
                const FString Source = Pin->DefaultTextValue.ToString();
                if (IsGameLabel(Source)) Sources.Add(Source.Replace(TEXT("\r"), TEXT("")));
                if (!bApply || (!Call && !Cast<UK2Node_FunctionResult>(Node)) || (Pin->LinkedTo.IsEmpty() && Source.IsEmpty())) continue;
                if (Pin->LinkedTo.Num() == 1)
                    if (auto* Existing = Cast<UK2Node_CallFunction>(Pin->LinkedTo[0]->GetOwningNode()))
                        if (Existing->FunctionReference.GetMemberName() == TEXT("TranslateText")) continue;
                auto* Translate = NewObject<UK2Node_CallFunction>(Graph);
                Translate->SetFromFunction(StaticClass()->FindFunctionByName(GET_FUNCTION_NAME_CHECKED(UGameTranslationsFunctionLibrary, TranslateText)));
                Graph->AddNode(Translate, false, false);
                Translate->CreateNewGuid();
                Translate->AllocateDefaultPins();
                Translate->NodePosX = Node->NodePosX - 240;
                Translate->NodePosY = Node->NodePosY + 160;
                Translate->NodeComment = TEXT("Manual game translation");
                auto* Input = Translate->FindPinChecked(TEXT("Source"));
                Input->DefaultTextValue = Pin->DefaultTextValue;
                Input->DefaultValue = Pin->DefaultValue;
                const auto Links = Pin->LinkedTo;
                Pin->BreakAllPinLinks();
                for (auto* Link : Links) bConnectionsValid &= Schema->TryCreateConnection(Link, Input);
                bConnectionsValid &= Schema->TryCreateConnection(Translate->GetReturnValuePin(), Pin);
            }
        }
    }
    if (bApply)
    {
        // Native settings/loading classes already inherit the translated widget base.
        if (auto* WidgetBP = Cast<UWidgetBlueprint>(Blueprint))
            if (WidgetBP->ParentClass == UUserWidget::StaticClass())
            {
                WidgetBP->ParentClass = UGameTranslationWidget::StaticClass();
                FBlueprintEditorUtils::RefreshAllNodes(WidgetBP);
            }
        FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);
        FKismetEditorUtilities::CompileBlueprint(Blueprint);
        if (!bConnectionsValid || Blueprint->Status == BS_Error) return {TEXT("TRANSLATION_COMPILE_ERROR")};
        Blueprint->MarkPackageDirty();
    }
#endif
    TArray<FString> Result = Sources.Array();
    Result.Sort();
    return Result;
}


bool UGameTranslationsFunctionLibrary::PrepareSettingsLanguage(UBlueprint* Blueprint)
{
#if WITH_EDITOR
    auto* BP = Cast<UWidgetBlueprint>(Blueprint);
    if (!BP || !BP->WidgetTree || !BP->ParentClass->IsChildOf(UApexSettingsWidget::StaticClass())) return false;
    auto* Preview = NewObject<UApexSettingsWidget>(GetTransientPackage());
    Preview->WidgetTree = DuplicateObject<UWidgetTree>(BP->WidgetTree, Preview, TEXT("WidgetTree"));
    Preview->MainControls = Cast<UCanvasPanel>(Preview->WidgetTree->FindWidget(TEXT("SettingsMainControls")));
    Preview->Pages = Cast<UWidgetSwitcher>(Preview->WidgetTree->FindWidget(TEXT("SettingsPages")));
    Preview->EnsureLanguagePage();
    BP->Modify();
    BP->WidgetTree->Rename(nullptr, GetTransientPackage(), REN_DontCreateRedirectors | REN_NonTransactional);
    BP->WidgetTree = DuplicateObject<UWidgetTree>(Preview->WidgetTree, BP, TEXT("WidgetTree"));
    BP->WidgetTree->ForEachWidget([BP](UWidget* Widget)
    {
        if (!BP->WidgetVariableNameToGuidMap.Contains(Widget->GetFName()))
            BP->WidgetVariableNameToGuidMap.Add(Widget->GetFName(), FGuid::NewGuid());
    });
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(BP);
    FKismetEditorUtilities::CompileBlueprint(BP);
    BP->MarkPackageDirty();
    return BP->Status != BS_Error;
#else
    return false;
#endif
}
