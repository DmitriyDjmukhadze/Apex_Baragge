#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "CombatTargetLibrary.generated.h"

class AAircraftWreck;
class UBlueprint;

/**
 * Shared target destruction and player feedback for the existing projectile graphs.
 */
UCLASS()
class APEX_BARAGGE_API UCombatTargetLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:

    // Replace a destroyed aircraft with a physical wreck and notify its player's HUD once.
    UFUNCTION(BlueprintCallable, Category = "Combat")
    static bool DestroyCombatTarget(AActor* Target, AActor* Projectile, TSubclassOf<AAircraftWreck> WreckClass);

    // Replace the previous notification without taking focus from gameplay.
    static void ShowTargetDestroyed(AActor* Projectile);

    // Replace only external-target Destroy Actor calls, preserving projectile cleanup.
    UFUNCTION(BlueprintCallable, meta = (DevelopmentOnly))
    static int32 InstallProjectileFeedback(UBlueprint* Blueprint, TSubclassOf<AAircraftWreck> WreckClass);
};
