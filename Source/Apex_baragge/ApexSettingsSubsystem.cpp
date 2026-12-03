#include "ApexSettingsSubsystem.h"
#include "GameTranslationsFunctionLibrary.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"

namespace
{
    // Keep the save slot name stable so preferences survive game restarts.
    const FString Slot = TEXT("ApexPlayerSettings");
    // Choose a readable label for an input action and its default key.
    FText BindingLabel(const FString& Action, FKey Key)
    {
        // Opposite movement directions share actions, so their labels also depend on the key.
        if (Action == TEXT("IA_MoveForward") && Key == EKeys::W) return UGameTranslationsFunctionLibrary::TranslateString(TEXT("Move Forward"));
        if (Action == TEXT("IA_MoveForward") && Key == EKeys::S) return UGameTranslationsFunctionLibrary::TranslateString(TEXT("Move Backward"));
        if (Action == TEXT("IA_MoveRightLeft") && Key == EKeys::A) return UGameTranslationsFunctionLibrary::TranslateString(TEXT("Turn Left"));
        if (Action == TEXT("IA_MoveRightLeft") && Key == EKeys::D) return UGameTranslationsFunctionLibrary::TranslateString(TEXT("Turn Right"));
        static const TMap<FString, FString> Names = {
            {TEXT("IA_AttackMainGun"), TEXT("Fire Cannon")},  {TEXT("IA_AttackMissles"), TEXT("Launch Missile")},
            {TEXT("IA_StartStopReloading"), TEXT("Reload")},  {TEXT("IA_Brake"), TEXT("Brake")},
            {TEXT("IA_SwitchCamera"), TEXT("Switch camera / Zoom in")}, {TEXT("IA_Aiming"), TEXT("Aim")},
            {TEXT("IA_AimCloser"), TEXT("Scope Zoom")},       {TEXT("IA_LookAround"), TEXT("Free Look")},
            {TEXT("IA_ToggleHelp"), TEXT("Controls Help")},   {TEXT("IA_LockOn"), TEXT("Lock Target")}};
        if (const FString* Label = Names.Find(Action)) return UGameTranslationsFunctionLibrary::TranslateString(*Label);
        return UGameTranslationsFunctionLibrary::TranslateString(Action.Replace(TEXT("IA_"), TEXT("")));
    }
}


// Combine the action path and default key into a stable binding identifier.
FString UApexSettingsSubsystem::BindingId(const FString& ActionPath, const FKey& Key)
{
    return ActionPath + TEXT("|") + Key.ToString();
}


// Check whether the key can be assigned in the controls menu.
bool UApexSettingsSubsystem::IsBindable(const FKey& Key)
{
    return Key.IsValid() && !Key.IsAxis1D() && !Key.IsAxis2D() && !Key.IsAxis3D() && !Key.IsGamepadKey() &&
           !Key.IsTouch() && Key != EKeys::Escape && Key != EKeys::Tilde;
}


// Load saved preferences, input mappings and audio assets.
void UApexSettingsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    // Use default preferences when no compatible save is available.
    Saved = Cast<UApexSettingsSave>(UGameplayStatics::LoadGameFromSlot(Slot, 0));
    if (!Saved) Saved = NewObject<UApexSettingsSave>(this);
    if (!UGameTranslationsFunctionLibrary::LanguageCodes().Contains(Saved->Language)) Saved->Language = TEXT("EN");
    UGameTranslationsFunctionLibrary::TranslationIndex(Saved->Language);
    // Resolve assets configured for this subsystem before applying player preferences.
    Context = Cast<UInputMappingContext>(InputMappingContextPath.TryLoad());
    MasterClass = Cast<USoundClass>(MasterSoundClassPath.TryLoad());
    EffectsClass = Cast<USoundClass>(EffectsSoundClassPath.TryLoad());
    MusicClass = Cast<USoundClass>(MusicSoundClassPath.TryLoad());
    Mix = NewObject<USoundMix>(this);
    // Keep the volume mix active instead of letting it expire after a fixed duration.
    Mix->Duration = -1.f;
    if (Context)
    {
        // Capture the original keys and mapping indices before applying any saved overrides.
        const auto& Mappings = Context->GetMappings();
        for (int32 Index = 0; Index < Mappings.Num(); ++Index)
        {
            const auto& Mapping = Mappings[Index];
            if (!Mapping.Action || !IsBindable(Mapping.Key)) continue;
            FApexControlBinding Binding;
            Binding.Id = BindingId(Mapping.Action->GetPathName(), Mapping.Key);
            Binding.Label = BindingLabel(Mapping.Action->GetName(), Mapping.Key);
            Binding.DefaultKey = Binding.CurrentKey = Mapping.Key;
            Binding.MappingIndex = Index;
            Bindings.Add(Binding);
        }
        FText Error;
        // Fall back to the original mappings if saved overrides no longer pass validation.
        if (!ValidateOverrides(Saved->KeyOverrides, Error)) Saved->KeyOverrides.Reset();
        ApplyBindings();
    }
    // Reapply volume preferences to each newly loaded world.
    MapLoadedHandle = FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &ThisClass::OnMapLoaded);
}


// Remove the map callback and restore the original input mappings.
void UApexSettingsSubsystem::Deinitialize()
{
    FCoreUObjectDelegates::PostLoadMapWithWorld.Remove(MapLoadedHandle);
    // Restore shared asset memory for the next PIE session; the asset is never saved.
    if (Context)
        for (const auto& Binding : Bindings)
            if (Context->GetMappings().IsValidIndex(Binding.MappingIndex))
                Context->GetMapping(Binding.MappingIndex).Key = Binding.DefaultKey;
    Super::Deinitialize();
}


// Return the control bindings with saved key overrides applied.
TArray<FApexControlBinding> UApexSettingsSubsystem::GetBindings() const
{
    TArray<FApexControlBinding> Result = Bindings;
    for (auto& Binding : Result)
        if (const FKey* Key = Saved->KeyOverrides.Find(Binding.Id)) Binding.CurrentKey = *Key;
    return Result;
}


// Reject unsupported keys and conflicts with other bindings.
bool UApexSettingsSubsystem::ValidateOverrides(const TMap<FString, FKey>& Overrides, FText& Error) const
{
    // Track effective keys so overrides cannot silently reuse another binding.
    TMap<FKey, FString> Used;
    for (const auto& Binding : Bindings)
    {
        const FKey Key = Overrides.Contains(Binding.Id) ? Overrides[Binding.Id] : Binding.DefaultKey;
        if (!IsBindable(Key))
        {
            Error = UGameTranslationsFunctionLibrary::TranslateString(TEXT("This key is reserved or unsupported."));
            return false;
        }
        if (const FString* Other = Used.Find(Key))
        {
            // Keep any overlaps intentionally present in the original mapping context.
            const bool bDefaultOverlap = !Overrides.Contains(Binding.Id) && !Overrides.Contains(*Other);
            if (!bDefaultOverlap)
            {
                Error = FText::Format(UGameTranslationsFunctionLibrary::TranslateString(TEXT("Key {0} is already in use.")), Key.GetDisplayName());
                return false;
            }
        }
        Used.Add(Key, Binding.Id);
    }
    return true;
}


// Update the input mappings and rebuild each local player input context.
void UApexSettingsSubsystem::ApplyBindings()
{
    if (!Context) return;
    for (const auto& Binding : Bindings)
        if (Context->GetMappings().IsValidIndex(Binding.MappingIndex))
            Context->GetMapping(Binding.MappingIndex).Key =
                Saved->KeyOverrides.Contains(Binding.Id) ? Saved->KeyOverrides[Binding.Id] : Binding.DefaultKey;
    // Flush cached mappings so local players immediately receive the updated keys.
    for (ULocalPlayer* Player : GetGameInstance()->GetLocalPlayers())
        if (auto* Enhanced = Player->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
            Enhanced->RequestRebuildControlMappings(FModifyContextOptions(),
                                                    EInputMappingRebuildType::RebuildWithFlush);
}


// Validate and save preferences before applying controls and audio.
bool UApexSettingsSubsystem::SavePreferences(const TMap<FString, FKey>& Overrides, float Master, float Effects,
                                             float Music, FName Language)
{
    if (Language.IsNone()) Language = Saved->Language;
    if (!UGameTranslationsFunctionLibrary::LanguageCodes().Contains(Language)) return false;
    FText Error;
    if (!ValidateOverrides(Overrides, Error)) return false;
    // Prepare a separate save object so a failed disk write preserves active preferences.
    auto* Candidate = NewObject<UApexSettingsSave>(this);
    Candidate->Language = Language;
    Candidate->KeyOverrides = Overrides;
    Candidate->MasterVolume = FMath::Clamp(Master, 0.f, 1.f);
    Candidate->EffectsVolume = FMath::Clamp(Effects, 0.f, 1.f);
    Candidate->MusicVolume = FMath::Clamp(Music, 0.f, 1.f);
    if (!UGameplayStatics::SaveGameToSlot(Candidate, Slot, 0)) return false;
    // Replace the active preferences only after the save operation succeeds.
    Saved = Candidate;
    UGameTranslationsFunctionLibrary::TranslationIndex(Saved->Language);
    ApplyBindings();
    ApplyAudio();
    return true;
}


// Apply audio preferences when this game instance loads a map.
void UApexSettingsSubsystem::OnMapLoaded(UWorld* World)
{
    if (World && World->GetGameInstance() == GetGameInstance()) ApplyAudio();
}


// Apply saved volume levels to the current world sound mix.
void UApexSettingsSubsystem::ApplyAudio()
{
    UWorld* World = GetWorld();
    if (!World || !Saved || !Mix || World->GetNetMode() == NM_DedicatedServer) return;
    // Push the mix once per world to avoid stacking it on repeated Apply calls.
    if (MixedWorld.Get() != World)
    {
        UGameplayStatics::PushSoundMixModifier(World, Mix);
        MixedWorld = World;
    }
    if (MasterClass)
        UGameplayStatics::SetSoundMixClassOverride(World, Mix, MasterClass, Saved->MasterVolume, 1.f, 0.f, true);
    if (EffectsClass)
        UGameplayStatics::SetSoundMixClassOverride(World, Mix, EffectsClass, Saved->EffectsVolume, 1.f, 0.f, true);
    if (MusicClass)
        UGameplayStatics::SetSoundMixClassOverride(World, Mix, MusicClass, Saved->MusicVolume, 1.f, 0.f, true);
}
