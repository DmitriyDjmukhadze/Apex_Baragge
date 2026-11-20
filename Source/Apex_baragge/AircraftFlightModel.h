#pragma once

#include "CoreMinimal.h"
#include "AircraftFlightModel.generated.h"

// SI units: kg, metres, seconds, square metres; world position remains in UE cm 
USTRUCT(BlueprintType)
struct APEX_BARAGGE_API FAircraftFlightSettings
{
    GENERATED_BODY()

    // Airframe.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Airframe", meta = (ClampMin = "1"))
    double MassKg = 10000.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Airframe", meta = (ClampMin = "0.1"))
    double WingAreaM2 = 50.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Airframe", meta = (ClampMin = "0.1"))
    double WingSpanM = 11.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Airframe", meta = (ClampMin = "0.1"))
    double MeanChordM = 4.5;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Airframe")
    FVector InertiaKgM2 = FVector(50000.0, 90000.0, 110000.0);

    // Engine.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Engine", meta = (ClampMin = "0"))
    double MaxThrustNewtons = 80000.0;

    // Flight settings.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flight", meta = (ClampMin = "10"))
    double CruiseSpeedMps = 140.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flight", meta = (ClampMin = "5"))
    double MinimumControlSpeedMps = 65.0;

    // Aerodynamics.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aerodynamics", meta = (ClampMin = "0.01"))
    double AirDensityKgM3 = 1.225;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aerodynamics")
    double LiftAtZeroAlpha = 0.08;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aerodynamics", meta = (ClampMin = "0.1"))
    double LiftSlopePerRadian = 4.5;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aerodynamics", meta = (ClampMin = "5", ClampMax = "35"))
    double StallAngleDegrees = 17.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aerodynamics", meta = (ClampMin = "0"))
    double ParasiticDrag = 0.025;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aerodynamics", meta = (ClampMin = "0"))
    double InducedDrag = 0.08;

    // Autopilot.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Autopilot", meta = (ClampMin = "5", ClampMax = "70"))
    double MaxBankDegrees = 45.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Autopilot", meta = (ClampMin = "5", ClampMax = "40"))
    double MaxPitchDegrees = 20.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Autopilot", meta = (ClampMin = "1"))
    double MaxClimbSpeedMps = 25.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Autopilot", meta = (ClampMin = "2"))
    double GuidanceLookAheadSeconds = 10.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Autopilot", meta = (ClampMin = "1"))
    double MaxRollRateDegrees = 45.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Autopilot", meta = (ClampMin = "1"))
    double MaxPitchRateDegrees = 20.0;

    bool bUseEgressAltitudeControl = false;
    bool bTrackExitGlideSlope = false;
    bool bAssistExitAltitude = false;
    bool bUseApproachSpeedBrake = false;
    double HorizontalGuidanceGain = 1.0;
    double CourseTurnRateDegrees = 0.0;
    double TurnSpeedMps = 0.0;
    double SpeedLimitMps = 0.0;
};

/**
 * Position, velocity and orientation tracked by the flight solver.
 */
struct APEX_BARAGGE_API FAircraftFlightState
{
    FVector PositionCm = FVector::ZeroVector;
    FVector VelocityMps = FVector::ZeroVector;
    FQuat Orientation = FQuat::Identity;
    FVector AngularVelocityBody = FVector::ZeroVector;
    double AlphaDegrees = 0.0;
    double LoadFactor = 0.0;
    double Throttle = 0.0;
    bool bStalled = false;
};

// Fixed-step six-degree-of-freedom rigid-body integration, independent of visuals

/**
 * Fixed-step aircraft flight simulation.
 */
class APEX_BARAGGE_API FAircraftFlightModel
{
public:
    static constexpr double CourseAssistMaxG = 1.25;

    // Compute the lift coefficient, including the post-stall blend.
    // Beyond stall, the linear lift curve blends into a separated-flow approximation.
    static double LiftCoefficient(double AlphaRadians, const FAircraftFlightSettings& Settings);

    // Advance the aircraft flight simulation by one time step.
    // Forces and velocities use SI units; world positions remain in centimeters.
    static bool Step(FAircraftFlightState& State, const FAircraftFlightSettings& Settings,
        const FVector& TargetCm, double MinimumAltitudeCm, double GravityMps2, double Dt);
};
