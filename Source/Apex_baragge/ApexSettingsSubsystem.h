#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameFramework/SaveGame.h"
#include "InputCoreTypes.h"
#include "ApexSettingsSubsystem.generated.h"

class UInputMappingContext;
class USoundClass;
class USoundMix;

/**
 * Stores player key overrides and volume preferences.
 */
UCLASS()
class APEX_BARAGGE_API UApexSettingsSave : public USaveGame
{
    GENERATED_BODY()
public:

    // Saved controls.
    // Only changed bindings are stored; missing entries use their original keys.
    UPROPERTY(SaveGame)
    TMap<FString, FKey> KeyOverrides;

    // Saved volume levels.
    UPROPERTY(SaveGame)
    float MasterVolume = 1.f;

    UPROPERTY(SaveGame)
    float EffectsVolume = 1.f;

    UPROPERTY(SaveGame)
    float MusicVolume = 1.f;

    UPROPERTY(SaveGame)
    FName Language = TEXT("EN");
};

/**
 * Describes one control binding and its original input mapping.
 */
USTRUCT(BlueprintType)
struct FApexControlBinding
{
    GENERATED_BODY()
    // Binding identity and display label.
    // Combines the action path and default key to distinguish mappings of the same action.
    UPROPERTY(BlueprintReadOnly)
    FString Id;

    UPROPERTY(BlueprintReadOnly)
    FText Label;

    // Original and currently assigned keys.
    UPROPERTY(BlueprintReadOnly)
    FKey DefaultKey;

    UPROPERTY(BlueprintReadOnly)
    FKey CurrentKey;

    // Index of the original input mapping.
    int32 MappingIndex = INDEX_NONE;
};

/**
 * Loads, validates and applies player control and audio preferences.
 */
UCLASS(Config = Game)
class APEX_BARAGGE_API UApexSettingsSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:

    // Load saved preferences, input mappings and audio assets.
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    // Remove the map callback and restore the original input mappings.
    virtual void Deinitialize() override;

    // Return the control bindings with saved key overrides applied.
    UFUNCTION(BlueprintPure)
    TArray<FApexControlBinding> GetBindings() const;

    // Apply saved volume levels to the current world sound mix.
    UFUNCTION(BlueprintCallable)
    void ApplyAudio();

    // Validate and save preferences before applying controls and audio.
    bool SavePreferences(const TMap<FString, FKey>& Overrides, float Master, float Effects, float Music, FName Language = NAME_None);

    // Reject unsupported keys and conflicts with other bindings.
    bool ValidateOverrides(const TMap<FString, FKey>& Overrides, FText& Error) const;

    // Return the saved control and audio preferences.
    const UApexSettingsSave* Preferences() const
    {
        return Saved;
    }

    // Combine the action path and default key into a stable binding identifier.
    static FString BindingId(const FString& ActionPath, const FKey& Key);

    // Check whether the key can be assigned in the controls menu.
    static bool IsBindable(const FKey& Key);

private:

    friend class FApexSettingsMenuTest;

    // Configured input and audio assets.
    UPROPERTY(Config)
    FSoftObjectPath InputMappingContextPath;

    UPROPERTY(Config)
    FSoftObjectPath MasterSoundClassPath;

    UPROPERTY(Config)
    FSoftObjectPath EffectsSoundClassPath;

    UPROPERTY(Config)
    FSoftObjectPath MusicSoundClassPath;

    // Loaded assets and saved preferences.
    UPROPERTY(Transient)
    TObjectPtr<UInputMappingContext> Context;

    UPROPERTY(Transient)
    TObjectPtr<UApexSettingsSave> Saved;

    UPROPERTY(Transient)
    TObjectPtr<USoundClass> MasterClass;

    UPROPERTY(Transient)
    TObjectPtr<USoundClass> EffectsClass;

    UPROPERTY(Transient)
    TObjectPtr<USoundClass> MusicClass;

    UPROPERTY(Transient)
    TObjectPtr<USoundMix> Mix;

    // Runtime bindings and map audio state.
    TArray<FApexControlBinding> Bindings;
    // Retain the callback handle so it can be removed during subsystem shutdown.
    FDelegateHandle MapLoadedHandle;
    // Track the world receiving the mix without keeping that world alive.
    TWeakObjectPtr<UWorld> MixedWorld;

    // Update the input mappings and rebuild each local player input context.
    void ApplyBindings();

    // Apply audio preferences when this game instance loads a map.
    void OnMapLoaded(UWorld* World);
};
