#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "VehicleNavigationLibrary.generated.h"

class AActor;
class UNavigationPath;

USTRUCT(BlueprintType)
struct APEX_BARAGGE_API FVehicleNavigationPlan
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Navigation")
    bool bHasPath = false;

    UPROPERTY(BlueprintReadOnly, Category = "Navigation")
    TObjectPtr<UNavigationPath> Path = nullptr;

    UPROPERTY(BlueprintReadOnly, Category = "Navigation")
    TArray<FVector> Points;

    UPROPERTY(BlueprintReadOnly, Category = "Navigation")
    int32 PointIndex = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Navigation")
    int32 TargetIndex = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Navigation")
    double PathLength = 1.0e20;

    UPROPERTY(BlueprintReadOnly, Category = "Navigation")
    double NextRepathTime = 0.0;
};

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