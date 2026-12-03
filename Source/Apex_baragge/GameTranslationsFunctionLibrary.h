// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameTranslationsFunctionLibrary.generated.h"


class UUserWidget;
class UBlueprint;

UENUM(BlueprintType)
enum class EGameMissionResult : uint8
{
	Defeat UMETA(DisplayName = "Defeat"),
	PartialVictory UMETA(DisplayName = "Partial Victory"),
	FullVictory UMETA(DisplayName = "Full Victory")
};


UCLASS()
class APEX_BARAGGE_API UGameTranslationsFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

private:

	static int32 LanguageNum;

public:

	// Language Choose: EN, RU, FR, LV, ZH, ES, BS, PT, SQ, SK, CS, HU
	UFUNCTION(BlueprintCallable, Category = "Translation")
	static void TranslationIndex(FName Language);

	// Menu_Play
	UFUNCTION(BlueprintCallable, Category = "Translation")
	static void Menu_Play(FText& Play, FText& Settings, FText& Exit);

	// Menu_Settings
	UFUNCTION(BlueprintCallable, Category = "Translation")
	static void Menu_Settings(FText& Audio, FText& Controls, FText& Display, FText& Language);

	// Menu_Settings_Controls
	UFUNCTION(BlueprintCallable, Category = "Translation")
	static void Menu_Settings_Controls(FText& ScopeZoom, FText& FireCannon, FText& LaunchMissile, FText& MoveForward, FText& TurnLeft, 
		FText& TurnRight, FText& Reload, FText& Brake, FText& SwitchCamera_ZoomIn, FText& Aim, FText& FreeLook, FText& LockTarget);

	// Mission result
	UFUNCTION(BlueprintCallable, Category = "Translation")
	static void Mission_Result(EGameMissionResult Result, FText& MissionEnd, FText& Reason);

	// Shared lookup for additional widget text, with English as the source.
	UFUNCTION(BlueprintPure, Category = "Translation")
	static FText TranslateText(FText Source);

	UFUNCTION(BlueprintPure, Category = "Translation")
	static FText TranslateString(const FString& Source);

	UFUNCTION(BlueprintPure, Category = "Translation")
	static FName GetLanguage();

	UFUNCTION(BlueprintCallable, Category = "Translation")
	static void ApplyWidgetTranslations(UUserWidget* Widget);

	UFUNCTION(BlueprintCallable, Category = "Translation", meta = (WorldContext = "WorldContextObject"))
	static void RefreshOpenWidgets(UObject* WorldContextObject);

	static const TArray<FName>& LanguageCodes();
	static const TArray<FString>& LanguageNames();

	// Editor setup does not change the selected runtime language.
	UFUNCTION(BlueprintCallable, Category = "Translation Editor", meta = (DevelopmentOnly))
	static TArray<FString> PrepareWidgetBlueprint(UBlueprint* Blueprint, bool bApply);

	UFUNCTION(BlueprintCallable, Category = "Translation Editor", meta = (DevelopmentOnly))
	static bool PrepareSettingsLanguage(UBlueprint* Blueprint);

	UFUNCTION(BlueprintCallable, Category = "Translation Editor", meta = (DevelopmentOnly))
	static TArray<FString> CleanupTranslationNodes(UBlueprint* Blueprint, bool bApply);
};

