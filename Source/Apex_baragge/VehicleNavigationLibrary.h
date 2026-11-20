#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "VehicleNavigationLibrary.generated.h"

class AActor;
class UNavigationPath;

/**
 * Path and route information returned to the vehicle controller.
 */
USTRUCT(BlueprintType)
struct APEX_BARAGGE_API FVehicleNavigationPlan
{
    GENERATED_BODY()

    // Navigation.
    UPROPERTY(BlueprintReadOnly, Category = "Navigation")
    bool bHasPath = false; // True only when a complete usable path has been selected.

    UPROPERTY(BlueprintReadOnly, Category = "Navigation")
    TObjectPtr<UNavigationPath> Path = nullptr;

    UPROPERTY(BlueprintReadOnly, Category = "Navigation")
    TArray<FVector> Points;

    UPROPERTY(BlueprintReadOnly, Category = "Navigation")
    int32 PointIndex = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Navigation")
    int32 TargetIndex = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Navigation")
    double PathLength = 1.0e20; // Length of the selected navigation path.

    UPROPERTY(BlueprintReadOnly, Category = "Navigation")
    double NextRepathTime = 0.0; // Earliest world time when another navigation update should be attempted.
};

/**
 * Blueprint helpers for vehicle route navigation.
 */
UCLASS()
class APEX_BARAGGE_API UVehicleNavigationLibrary
    : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "AI|Navigation",
        meta = (
            WorldContext = "WorldContextObject",
            DisplayName = "Rebuild Vehicle Navigation Path (C++)",
            AutoCreateRefTerm = "RoutePoints"
            ))

    // Find a usable path to an upcoming route point.
    static FVehicleNavigationPlan RebuildVehicleNavigationPath(
        const UObject* WorldContextObject,
        AActor* Vehicle,
        const TArray<FVector>& RoutePoints,
        int32 TargetPointIndex,
        int32 SearchAhead,
        double SwitchMargin,
        double RepathInterval,
        bool bShowDebugPath,
        UNavigationPath* PreviousPath
    );
};