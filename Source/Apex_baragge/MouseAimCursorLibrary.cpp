#include "MouseAimCursorLibrary.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "Components/PanelWidget.h"
#include "GameFramework/PlayerController.h"
#include "Layout/Geometry.h"

namespace MouseAimCursor
{
    struct FAxisBounds
    {
        double Min;
        double Max;
    };

    // Check that every supplied coordinate is a finite number.
    bool IsFinite(const FVector2D& Value)
    {
        return FMath::IsFinite(Value.X) && FMath::IsFinite(Value.Y);
    }


    // Calculate cursor limits from canvas size, image size, and the configured movement fraction.
    FAxisBounds MakeBounds(double CanvasSize, double ImageSize, double Fraction)
    {
        const double Center = CanvasSize * 0.5;
        const double HalfImage = FMath::Max(ImageSize * 0.5, 0.0);
        const double ViewportMin = FMath::Min(HalfImage, Center);
        const double ViewportMax = FMath::Max(CanvasSize - HalfImage, ViewportMin);
        const double HalfRange = CanvasSize * FMath::Clamp(Fraction, 0.0, 0.5);
        return {
            FMath::Max(ViewportMin, Center - HalfRange),
            FMath::Min(ViewportMax, Center + HalfRange)
        };
    }


    // Keep the cursor position inside its horizontal and vertical bounds.
    FVector2D ClampPosition(const FVector2D& Position,
        const FAxisBounds& X, const FAxisBounds& Y)
    {
        return FVector2D(
            FMath::Clamp(Position.X, X.Min, X.Max),
            FMath::Clamp(Position.Y, Y.Min, Y.Max));
    }


}

// Move and smooth the aiming cursor inside its canvas limits.
// The mouse delta changes the target first; the visible cursor then follows smoothly.
bool UMouseAimCursorLibrary::UpdateMouseAimCursor(UImage* CursorImage,
    APlayerController* PlayerController, FVector2D& TargetPosition,
    float DeltaTime, const FMouseAimCursorSettings& Settings)
{
    if (!IsValid(CursorImage) || !IsValid(PlayerController)
        || !PlayerController->IsLocalController())
    {
        return false;
    }

    UCanvasPanelSlot* CanvasSlot = UWidgetLayoutLibrary::SlotAsCanvasSlot(CursorImage);
    UPanelWidget* Parent = CursorImage->GetParent();
    if (!IsValid(CanvasSlot) || !IsValid(Parent))
    {
        return false;
    }

    // Validate the canvas and cursor geometry.
    const FVector2D CanvasSize = Parent->GetCachedGeometry().GetLocalSize();
    const FVector2D ImageSize = CanvasSlot->GetSize();
    const FVector2D CurrentPosition = CanvasSlot->GetPosition();
    if (!MouseAimCursor::IsFinite(CanvasSize) || CanvasSize.X <= 0.0 || CanvasSize.Y <= 0.0
        || !MouseAimCursor::IsFinite(ImageSize)
        || !MouseAimCursor::IsFinite(CurrentPosition)
        || !MouseAimCursor::IsFinite(TargetPosition)
        || !FMath::IsFinite(DeltaTime) || DeltaTime < 0.0f
        || !FMath::IsFinite(Settings.MouseScaleX) || !FMath::IsFinite(Settings.MouseScaleY)
        || !FMath::IsFinite(Settings.CenterHalfWidthFraction)
        || !FMath::IsFinite(Settings.CenterHalfHeightFraction)
        || !FMath::IsFinite(Settings.InterpSpeed))
    {
        return false;
    }

    const double RawScale = UWidgetLayoutLibrary::GetViewportScale(PlayerController);
    if (!FMath::IsFinite(RawScale))
    {
        return false;
    }
    const double ViewportScale = FMath::Max(RawScale, 0.01);
    const MouseAimCursor::FAxisBounds X = MouseAimCursor::MakeBounds(
        CanvasSize.X, ImageSize.X, Settings.CenterHalfWidthFraction);
    const MouseAimCursor::FAxisBounds Y = MouseAimCursor::MakeBounds(
        CanvasSize.Y, ImageSize.Y, Settings.CenterHalfHeightFraction);

    double MouseX = 0.0;
    double MouseY = 0.0;
    PlayerController->GetInputMouseDelta(MouseX, MouseY);
    if (!FMath::IsFinite(MouseX) || !FMath::IsFinite(MouseY))
    {
        return false;
    }

    // Mouse delta already describes movement during a frame: no DeltaTime here.
    const FVector2D InputStep(
        MouseX * Settings.MouseScaleX / ViewportScale,
        MouseY * Settings.MouseScaleY / ViewportScale);
    const FVector2D UnclampedTarget = TargetPosition + InputStep;
    if (!MouseAimCursor::IsFinite(UnclampedTarget))
    {
        return false;
    }

    // Keep the cursor in bounds and smooth its movement.
    const FVector2D NewTarget = MouseAimCursor::ClampPosition(UnclampedTarget, X, Y);
    const FVector2D SmoothedPosition = FMath::Vector2DInterpTo(
        CurrentPosition, NewTarget, DeltaTime, FMath::Max(Settings.InterpSpeed, 0.0f));
    const FVector2D NewPosition = MouseAimCursor::ClampPosition(SmoothedPosition, X, Y);

    TargetPosition = NewTarget;
    CanvasSlot->SetPosition(NewPosition);
    return true;
}

