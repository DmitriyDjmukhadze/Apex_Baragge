#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MouseAimCursorLibrary.generated.h"

class APlayerController;
class UImage;

/** Defaults copied from the selected WBP_AimCursor calculation. */

/**
 * Mouse sensitivity, cursor limits and smoothing settings.
 */
USTRUCT(BlueprintType)
struct APEX_BARAGGE_API FMouseAimCursorSettings
{
    GENERATED_BODY()

    // Mouse.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mouse")
    double MouseScaleX = 1.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mouse")
    double MouseScaleY = -1.0;

    // Fractions of the parent canvas size, on EACH side of its center.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bounds",
        meta = (ClampMin = "0.0", ClampMax = "0.5"))
    double CenterHalfWidthFraction = 0.005; // Allowed cursor half-width as a fraction of the canvas width.

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bounds",
        meta = (ClampMin = "0.0", ClampMax = "0.5"))
    double CenterHalfHeightFraction = 0.007; // Allowed cursor half-height as a fraction of the canvas height.

    // Smoothing.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Smoothing",
        meta = (ClampMin = "0.0"))
    float InterpSpeed = 5.0f; // How quickly the displayed cursor approaches its target position.
};

/** Local HUD update only. Owns no widgets, timers, input bindings, or Tick. */

/**
 * Blueprint helpers for the mouse aiming cursor.
 */
UCLASS()
class APEX_BARAGGE_API UMouseAimCursorLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    /** Reads mouse delta, clamps the target, and updates the image's Canvas Slot.
     * Call ONCE per widget frame, before UpdateScopeAimCursor overrides the scope view.
     * Returns false without changing TargetPosition when layout/inputs are unavailable.
     * Expected layout: fixed-size image, top-left anchors, alignment (0.5, 0.5).
     */
    UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category = "UI|Aim Cursor",
        meta = (DisplayName = "Update Mouse Aim Cursor (C++)",
            AdvancedDisplay = "Settings", AutoCreateRefTerm = "Settings"))

    // Move and smooth the aiming cursor inside its canvas limits.
    // The mouse delta changes the target first; the visible cursor then follows smoothly.
    static bool UpdateMouseAimCursor(
        UImage* CursorImage,
        APlayerController* PlayerController,
        UPARAM(ref) FVector2D& TargetPosition,
        float DeltaTime,
        const FMouseAimCursorSettings& Settings);
};
