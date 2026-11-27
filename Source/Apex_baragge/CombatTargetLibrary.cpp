#include "CombatTargetLibrary.h"
#include "AircraftWreck.h"
#include "AutonomousAircraft.h"
#include "MissileVehicleImpactComponent.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

#if WITH_EDITOR
#include "EdGraphSchema_K2.h"
#include "Engine/Blueprint.h"
#include "K2Node_CallFunction.h"
#include "K2Node_Self.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/KismetEditorUtilities.h"
#endif

// Replace a destroyed aircraft with a physical wreck and notify its player's HUD once.
bool UCombatTargetLibrary::DestroyCombatTarget(AActor* Target, AActor* Projectile, TSubclassOf<AAircraftWreck> WreckClass)
{
    if (!IsValid(Target) || Target->IsActorBeingDestroyed() || !Target->HasAuthority()) return false;
    if (Target == Projectile || Target->ActorHasTag(TEXT("CombatTargetDestroyed"))) return false;

    UE_LOG(LogTemp, Log, TEXT("CombatKill: target=%s projectile=%s player=%d wreckClass=%s"),
        *GetNameSafe(Target), *GetNameSafe(Projectile),
        UMissileVehicleImpactComponent::WasFiredByPlayer(Projectile), *GetNameSafe(WreckClass.Get()));
    Target->Tags.AddUnique(TEXT("CombatTargetDestroyed"));
    if (Target->IsA<AAutonomousAircraft>())
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        UClass* Class = WreckClass ? WreckClass.Get() : AAircraftWreck::StaticClass();
        auto* Wreck = Target->GetWorld()->SpawnActor<AAircraftWreck>(Class, Target->GetActorTransform(), Params);
        if (Wreck && !Wreck->InitializeFromAircraft(Target)) Wreck->Destroy();
        UE_LOG(LogTemp, Log, TEXT("CombatKill: wreck=%s active=%d"), *GetNameSafe(Wreck),
            IsValid(Wreck) && !Wreck->IsActorBeingDestroyed());
    }
    ShowTargetDestroyed(Projectile);
    Target->Destroy();
    return true;
}


// Replace the previous notification without taking focus from gameplay.
void UCombatTargetLibrary::ShowTargetDestroyed(AActor* Projectile)
{
    if (!Projectile || !UMissileVehicleImpactComponent::WasFiredByPlayer(Projectile)) return;
    UWorld* World = Projectile->GetWorld();
    if (!World || World->GetNetMode() == NM_DedicatedServer) return;

    auto* Player = Cast<APlayerController>(Projectile->GetInstigatorController());
    if (!Player)
    {
        if (const auto* Pawn = Cast<APawn>(Projectile->GetOwner())) Player = Cast<APlayerController>(Pawn->GetController());
        else Player = Cast<APlayerController>(Projectile->GetOwner());
    }
    if (!Player) Player = UGameplayStatics::GetPlayerController(World, 0);
    if (!Player || !Player->IsLocalController()) return;

    // Use the notification Widget Blueprint already authored for this project.
    UClass* Class = LoadClass<UUserWidget>(nullptr, TEXT("/Game/UI/WBP_TargedDestroyed.WBP_TargedDestroyed_C"));
    if (!Class) return;
    TArray<UUserWidget*> Previous;
    UWidgetBlueprintLibrary::GetAllWidgetsOfClass(World, Previous, Class, true);
    for (UUserWidget* Widget : Previous)
    {
        if (Widget->GetOwningPlayer() == Player) Widget->RemoveFromParent();
    }
    if (auto* Widget = CreateWidget<UUserWidget>(Player, Class))
    {
        Widget->SetVisibility(ESlateVisibility::HitTestInvisible);
        Widget->AddToViewport(20);
    }
}


// Replace only external-target Destroy Actor calls, preserving projectile cleanup.
int32 UCombatTargetLibrary::InstallProjectileFeedback(UBlueprint* Blueprint, TSubclassOf<AAircraftWreck> WreckClass)
{
#if WITH_EDITOR
    if (!Blueprint || !WreckClass) return INDEX_NONE;
    TArray<UEdGraph*> Graphs;
    Blueprint->GetAllGraphs(Graphs);
    int32 Replaced = 0;
    const auto* Schema = GetDefault<UEdGraphSchema_K2>();
    UFunction* Function = StaticClass()->FindFunctionByName(GET_FUNCTION_NAME_CHECKED(UCombatTargetLibrary, DestroyCombatTarget));
    for (UEdGraph* Graph : Graphs)
    {
        const auto Nodes = Graph->Nodes;
        for (UEdGraphNode* Node : Nodes)
        {
            auto* Old = Cast<UK2Node_CallFunction>(Node);
            if (!Old || Old->FunctionReference.GetMemberName() != TEXT("K2_DestroyActor")) continue;
            UEdGraphPin* Target = Old->FindPin(UEdGraphSchema_K2::PN_Self);
            if (!Target || Target->LinkedTo.IsEmpty()) continue;

            auto* Call = NewObject<UK2Node_CallFunction>(Graph);
            Call->SetFromFunction(Function);
            Graph->AddNode(Call, false, false);
            Call->CreateNewGuid();
            Call->AllocateDefaultPins();
            Call->NodePosX = Old->NodePosX;
            Call->NodePosY = Old->NodePosY;
            auto* Self = NewObject<UK2Node_Self>(Graph);
            Graph->AddNode(Self, false, false);
            Self->CreateNewGuid();
            Self->AllocateDefaultPins();
            Self->NodePosX = Call->NodePosX - 180;
            Self->NodePosY = Call->NodePosY + 140;
            bool bOK = Schema->TryCreateConnection(Self->FindPin(UEdGraphSchema_K2::PN_Self), Call->FindPin(TEXT("Projectile")));
            Schema->TrySetDefaultObject(*Call->FindPin(TEXT("WreckClass")), WreckClass.Get());
            const TPair<FName, FName> Pins[] = {
                {UEdGraphSchema_K2::PN_Execute, UEdGraphSchema_K2::PN_Execute},
                {UEdGraphSchema_K2::PN_Then, UEdGraphSchema_K2::PN_Then},
                {UEdGraphSchema_K2::PN_Self, TEXT("Target")}
            };
            for (const auto& Pair : Pins)
            {
                UEdGraphPin* From = Old->FindPin(Pair.Key);
                UEdGraphPin* To = Call->FindPin(Pair.Value);
                const auto Links = From->LinkedTo;
                From->BreakAllPinLinks();
                for (UEdGraphPin* Link : Links) bOK &= Schema->TryCreateConnection(Link, To);
            }
            if (!bOK) return INDEX_NONE;
            FBlueprintEditorUtils::RemoveNode(Blueprint, Old, true);
            ++Replaced;
        }
    }
    if (Replaced > 0)
    {
        FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);
        FKismetEditorUtilities::CompileBlueprint(Blueprint);
        if (Blueprint->Status == BS_Error) return INDEX_NONE;
        Blueprint->MarkPackageDirty();
    }
    return Replaced;
#else
    return INDEX_NONE;
#endif
}
