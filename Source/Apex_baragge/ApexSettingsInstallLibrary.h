#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "ApexSettingsInstallLibrary.generated.h"

class UBlueprint;
class UUserWidget;

/**
 * Editor helpers for preparing the settings Widget Blueprint.
 */
UCLASS()
class APEX_BARAGGE_API UApexSettingsInstallLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, meta=(DevelopmentOnly))
    static bool BuildPauseEscape(UBlueprint* Blueprint);

    UFUNCTION(BlueprintCallable, meta=(DevelopmentOnly))
    static FString InspectPauseEscape(UBlueprint* Blueprint);

    // Describe the widget hierarchy and canvas layout for editor inspection.
    UFUNCTION(BlueprintCallable, meta = (DevelopmentOnly))
    static FString InspectSettings(UBlueprint* Blueprint);

    // Replaces existing Blueprint graphs and its Designer tree with the native settings screen.
    // Build the settings Widget Blueprint and prepare its audio classes.
    UFUNCTION(BlueprintCallable, meta = (DevelopmentOnly))
    static bool InstallSettings(UBlueprint* Blueprint, TSubclassOf<UUserWidget> MainMenuClass);

    // Uses exact source text as the lookup key; returns false without editor support.
    // Replace matching text labels in the settings Widget Blueprint.
    UFUNCTION(BlueprintCallable, meta = (DevelopmentOnly))
    static bool TranslateSettings(UBlueprint* Blueprint, const TMap<FString, FString>& Labels);
};
