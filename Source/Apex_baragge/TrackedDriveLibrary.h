#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "TrackedDriveLibrary.generated.h"

class UPrimitiveComponent;

// Defaults match the existing CalculateTrackForce Blueprint. Acceleration units: cm/s^2. */
USTRUCT(BlueprintType)
struct APEX_BARAGGE_API FTrackedDriveForceSettings
{
    GENERATED_BODY()

    // Drive.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drive", meta = (ClampMin = "0.0"))
    double ForwardAcceleration = 780.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drive", meta = (ClampMin = "0.0"))
    double ReverseAcceleration = 800.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drive", meta = (ClampMin = "0.0"))
    double BrakeAcceleration = 1200.0;

    // Response.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Response", meta = (ClampMin = "0.0"))
    double DriveResponse = 3.0; // Gain used to close the gap between requested and measured forward speed.

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Response", meta = (ClampMin = "0.0"))
    double SteeringResponse = 8.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Response", meta = (ClampMin = "0.0"))
    double LateralGripResponse = 8.0; // Gain used to oppose sideways movement at a track contact.

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Response", meta = (ClampMin = "0.0"))
    double CoastResponse = 1.2;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Response", meta = (ClampMin = "0.0"))
    double CombinedBrakeResponse = 8.0;

    // Traction.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traction", meta = (ClampMin = "0.0"))
    double TractionCoefficient = 1.3; // Shared friction limit for drive, steering and sideways grip.

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traction", meta = (ClampMin = "0.0"))
    double GravityAcceleration = 980.0;

    // Steering.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Steering", meta = (ClampMin = "0.0"))
    double ReverseSteeringThreshold = 20.0; // Backward-speed threshold at which steering input is reversed.
};

// Stateless calculation only: no Tick, traces, ownership changes or force application. */
UCLASS()
class APEX_BARAGGE_API UTrackedDriveLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:

    // Returns a WORLD-SPACE FORCE for ONE track. Apply it to Body at ContactPoint. */
    UFUNCTION(BlueprintPure, Category = "Vehicle|Tracks",
        meta = (DisplayName = "Calculate Track Force (C++)", Keywords = "SPAA tracked ground traction",
            AdvancedDisplay = "Settings", AutoCreateRefTerm = "Settings", ReturnDisplayName = "Force"))

    // Calculate the force applied at one track contact.
    // The caller applies the returned force to the physics body.
    static FVector CalculateGroundTrackForce(
        UPrimitiveComponent* Body,
        const FVector& GroundNormal,
        const FVector& ContactPoint,
        const FVector& CenterVelocity,
        const FVector& PointVelocity,
        double DeltaSeconds,
        bool bForwardHeld,
        bool bReverseHeld,
        double SteerInput,
        double MaxForwardSpeed,
        double MaxReverseSpeed,
        double MaxTurnSpeed,
        const FTrackedDriveForceSettings& Settings);
};
