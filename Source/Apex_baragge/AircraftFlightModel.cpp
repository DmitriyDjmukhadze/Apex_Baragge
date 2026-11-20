#include "AircraftFlightModel.h"
#include "Math/RotationMatrix.h"

namespace AirModel
{
    // Validate a scalar and enforce a positive lower bound.
    double Positive(double V, double Fallback, double Min = 0.001)
    {
        return FMath::IsFinite(V) ? FMath::Max(V, Min) : Fallback;
    }


    // Clamp the three vector components to their permitted magnitudes.
    FVector Limit(const FVector& V, const FVector& Max)
    {
        return FVector(FMath::Clamp(V.X, -Max.X, Max.X),
            FMath::Clamp(V.Y, -Max.Y, Max.Y), FMath::Clamp(V.Z, -Max.Z, Max.Z));
    }


}

// Compute the lift coefficient, including the post-stall blend.
// Beyond stall, the linear lift curve blends into a separated-flow approximation.
double FAircraftFlightModel::LiftCoefficient(double Alpha, const FAircraftFlightSettings& S)
{
    const double Stall = FMath::DegreesToRadians(FMath::Clamp(S.StallAngleDegrees, 5.0, 35.0));

    const double Linear = S.LiftAtZeroAlpha + AirModel::Positive(S.LiftSlopePerRadian, 4.5) * Alpha;

    const double Blend = FMath::Clamp((FMath::Abs(Alpha) - Stall) / FMath::DegreesToRadians(20.0), 0.0, 1.0);

    // Beyond stall the linear lift law gives way to a separated-flow approximation.
    return FMath::Lerp(FMath::Clamp(Linear, -1.6, 1.6), 1.1 * FMath::Sin(2.0 * Alpha), Blend);
}


// Advance the aircraft flight simulation by one time step.
// Forces and velocities use SI units; world positions remain in centimeters.
bool FAircraftFlightModel::Step(FAircraftFlightState& X, const FAircraftFlightSettings& S,

    const FVector& TargetCm, double MinimumAltitudeCm, double GravityMps2, double Dt)
{

    // Validate the simulation state.
    if (!FMath::IsFinite(Dt) || Dt <= 0.0 || Dt > 0.05 || TargetCm.ContainsNaN()
        || X.PositionCm.ContainsNaN() || X.VelocityMps.ContainsNaN()
        || X.AngularVelocityBody.ContainsNaN() || X.Orientation.ContainsNaN()) return false;

    // Airframe values and aerodynamic forces.
    const double Mass = AirModel::Positive(S.MassKg, 10000.0, 1.0);

    const double Area = AirModel::Positive(S.WingAreaM2, 50.0, 0.1);

    const double Span = AirModel::Positive(S.WingSpanM, 11.0, 0.1);

    const double Chord = AirModel::Positive(S.MeanChordM, 4.5, 0.1);

    const double G = AirModel::Positive(FMath::Abs(GravityMps2), 9.81, 0.01);

    const double Speed = X.VelocityMps.Size();

    if (!FMath::IsFinite(Speed) || Speed > 2000.0)
        return false;

    X.Orientation.Normalize();

    const FVector Forward = X.Orientation.GetAxisX();

    const FVector Up = X.Orientation.GetAxisZ();

    const FVector LocalV = X.Orientation.UnrotateVector(X.VelocityMps);

    const FVector AirDirection = Speed > 0.1 ? X.VelocityMps / Speed : Forward;

    const double Alpha = FMath::Atan2(-LocalV.Z, FMath::Max(LocalV.X, 0.01));

    const double Beta = FMath::Atan2(LocalV.Y, FMath::Max(FMath::Abs(LocalV.X), 0.01));

    const double Q = 0.5 * AirModel::Positive(S.AirDensityKgM3, 1.225) * Speed * Speed;

    const double Cl = LiftCoefficient(Alpha, S);

    const double Cd = AirModel::Positive(S.ParasiticDrag, 0.025, 0.0)
        + AirModel::Positive(S.InducedDrag, 0.08, 0.0) * Cl * Cl
        + 0.9 * FMath::Square(FMath::Sin(Alpha)) + 0.6 * FMath::Square(FMath::Sin(Beta));

    const FVector LiftDirection = FVector::VectorPlaneProject(Up, AirDirection).GetSafeNormal();

    const FVector SideDirection = FVector::VectorPlaneProject(X.Orientation.GetAxisY(), AirDirection).GetSafeNormal();

    const FVector Lift = LiftDirection * (Q * Area * Cl);

    const FVector Drag = -AirDirection * (Q * Area * Cd);

    const FVector SideForce = -SideDirection * (Q * Area * 0.6 * FMath::Sin(Beta));


    // Guidance and the requested flight attitude.
    const FVector ToGoal = TargetCm - X.PositionCm;

    const double DesiredYaw = FMath::RadiansToDegrees(FMath::Atan2(ToGoal.Y, ToGoal.X));

    const double CurrentYaw = X.Orientation.Rotator().Yaw;

    const double HeadingError = FMath::DegreesToRadians(FMath::FindDeltaAngleDegrees(CurrentYaw, DesiredYaw));

    const double HorizontalSpeed = X.VelocityMps.Size2D();
    const double MinimumTurnSpeed = AirModel::Positive(S.MinimumControlSpeedMps, 65.0, 5.0);
    const bool bAssistCourse = S.CourseTurnRateDegrees > 0.0 && HorizontalSpeed >= MinimumTurnSpeed;
    const FVector CourseRight = FVector::CrossProduct(FVector::UpVector, X.VelocityMps.GetSafeNormal2D());
    const double CourseError = bAssistCourse ? FMath::DegreesToRadians(
        FMath::FindDeltaAngleDegrees(X.VelocityMps.Rotation().Yaw, DesiredYaw)) : HeadingError;
    const double CourseRateLimit = FMath::DegreesToRadians(S.CourseTurnRateDegrees);
    const double CourseRateRequest = FMath::Clamp(CourseError / (S.bUseApproachSpeedBrake ? 1.35 : 2.0), -CourseRateLimit, CourseRateLimit);

    const double LookAhead = FMath::Max(500.0, Speed * AirModel::Positive(S.GuidanceLookAheadSeconds, 10.0, 2.0));

    const double LateralAcceleration = S.HorizontalGuidanceGain * 2.0 * Speed * Speed / LookAhead
        * FMath::Sin(FMath::Clamp(HeadingError, -PI / 2.0, PI / 2.0));


    double MaxBank = 70.0;
    if (S.HorizontalGuidanceGain > 1.0)
    {
        const double ReserveAlpha = FMath::DegreesToRadians(FMath::Clamp(S.StallAngleDegrees - 4.0, 1.0, 30.0));
        const double AvailableLift = Q * Area * LiftCoefficient(ReserveAlpha, S);
        const double WeightFraction = Mass * G * 1.1 / FMath::Max(AvailableLift, 1.0);
        MaxBank = FMath::Clamp(FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(WeightFraction, 0.0, 1.0))),
            5.0, 78.0);
    }
    const double BankLimit = FMath::DegreesToRadians(FMath::Clamp(S.MaxBankDegrees, 5.0, MaxBank));

    const double TurnDemand = bAssistCourse ? HorizontalSpeed * CourseRateRequest : LateralAcceleration;
    const double Bank = FMath::Clamp(FMath::Atan2(TurnDemand, G), -BankLimit, BankLimit);

    const double AltitudeErrorM = (FMath::Max(TargetCm.Z, MinimumAltitudeCm) - X.PositionCm.Z) * 0.01;

    const double ClimbLimit = AirModel::Positive(S.MaxClimbSpeedMps, 25.0, 1.0);

    const double RequestedClimbMps = S.bUseEgressAltitudeControl
        ? AltitudeErrorM * 0.45 - X.VelocityMps.Z * 0.5
        : AltitudeErrorM * 0.08 - (S.CourseTurnRateDegrees > 0.0 ? X.VelocityMps.Z * 0.25 : 0.0);
    double Climb = FMath::Clamp(RequestedClimbMps, -ClimbLimit, ClimbLimit);
    double LiftAcceleration = G;
    if (S.bTrackExitGlideSlope)
    {
        // Lead the descent so vertical error closes before the aircraft crosses the gate.
        const double ArrivalTime = ToGoal.Size2D() * 0.01 / FMath::Max(HorizontalSpeed, 10.0);
        const double ResponseTime = FMath::Clamp(ArrivalTime * 0.65, 1.5, 8.0);
        Climb = FMath::Clamp(AltitudeErrorM / ResponseTime, -ClimbLimit, ClimbLimit);

        // Track vertical speed by changing lift relative to the current flight path.
        // A terrain floor above the gate still takes precedence over its center.
        const double VerticalAcceleration = (Climb - X.VelocityMps.Z) * 0.8;
        LiftAcceleration += FMath::Clamp(VerticalAcceleration, -0.35 * G, 0.35 * G);
    }
    const double Gamma = S.bTrackExitGlideSlope
        ? FMath::Atan2(X.VelocityMps.Z, FMath::Max(HorizontalSpeed, 10.0))
        : FMath::Asin(FMath::Clamp(Climb / FMath::Max(Speed, 10.0), -0.5, 0.5));

    // Estimate the lift needed to support the requested bank and vertical motion.
    const double RequiredCl = Mass * LiftAcceleration / FMath::Max(Q * Area * FMath::Cos(Bank), 1.0);

    const double TrimAlpha = FMath::Clamp((RequiredCl - S.LiftAtZeroAlpha)
        / AirModel::Positive(S.LiftSlopePerRadian, 4.5), -0.05,
        FMath::DegreesToRadians(FMath::Clamp(S.StallAngleDegrees - 3.0, 2.0, 30.0)));


    const double MinPitchDegrees = S.bTrackExitGlideSlope ? -25.0 : -15.0;
    double Pitch = FMath::Clamp(Gamma + TrimAlpha, FMath::DegreesToRadians(MinPitchDegrees),
        FMath::DegreesToRadians(FMath::Clamp(S.MaxPitchDegrees, 5.0, 40.0)));


    if (Speed < AirModel::Positive(S.MinimumControlSpeedMps, 65.0, 5.0))
        Pitch = FMath::Min(Pitch, FMath::DegreesToRadians(-8.0));


    const double NoseCorrection = bAssistCourse ? FMath::Clamp(
        FMath::FindDeltaAngleDegrees(CurrentYaw, X.VelocityMps.Rotation().Yaw), -15.0, 15.0) : 0.0;
    const FVector DesiredForward = FRotator(FMath::RadiansToDegrees(Pitch), CurrentYaw + NoseCorrection, 0.0).Vector();

    const FVector LevelRight = FVector::CrossProduct(FVector::UpVector, DesiredForward).GetSafeNormal();

    const FVector LevelUp = FVector::CrossProduct(DesiredForward, LevelRight).GetSafeNormal();

    const FVector DesiredUp = LevelUp * FMath::Cos(Bank) + LevelRight * FMath::Sin(Bank);

    const FQuat DesiredQ = FRotationMatrix::MakeFromXZ(DesiredForward, DesiredUp).ToQuat();
    FQuat Error = DesiredQ * X.Orientation.Inverse();

    if (Error.W < 0.0)
        Error = Error * -1.0;

    FVector ErrorAxis;

    double ErrorAngle;

    Error.ToAxisAndAngle(ErrorAxis, ErrorAngle);

    const FVector AngleLocal = X.Orientation.UnrotateVector(ErrorAxis * ErrorAngle);

    const double BankFraction = bAssistCourse && FMath::Abs(Bank) > 0.01
        ? FMath::Clamp(FVector::DotProduct(Up, CourseRight) / FMath::Sin(Bank), 0.0, 1.0) : 0.0;
    const double YawRate = bAssistCourse ? CourseRateRequest * BankFraction
        : G * FMath::Tan(Bank) / FMath::Max(Speed, 10.0);

    FVector DesiredOmega = AngleLocal * 1.8
        + X.Orientation.UnrotateVector(FVector::UpVector * YawRate);

    DesiredOmega = AirModel::Limit(DesiredOmega, FVector(
        FMath::DegreesToRadians(AirModel::Positive(S.MaxRollRateDegrees, 45.0, 1.0)),
        FMath::DegreesToRadians(AirModel::Positive(S.MaxPitchRateDegrees, 20.0, 1.0)), bAssistCourse ? 0.55 : 0.4));

    // Control moments and angular acceleration.
    const FVector Inertia(FMath::Max(S.InertiaKgM2.X, 1.0),
        FMath::Max(S.InertiaKgM2.Y, 1.0), FMath::Max(S.InertiaKgM2.Z, 1.0));

    const FVector Demand = Inertia * (DesiredOmega - X.AngularVelocityBody) * 5.0;


    // Control moments are limited by dynamic pressure and geometry, not by
    // setting rotation directly. At zero airspeed the control surfaces lose authority.
    const FVector MaxMoment = FVector(Span * 0.08, Chord * 0.12, Span * 0.06) * (Q * Area);

    const FVector ControlMoment = AirModel::Limit(Demand, MaxMoment);

    const FVector AeroDamping = -X.AngularVelocityBody * FVector(Span * Span * 0.06,
        Chord * Chord * 0.10, Span * Span * 0.08) * (Q * Area / FMath::Max(2.0 * Speed, 1.0));


    const FVector AngularMomentum = Inertia * X.AngularVelocityBody;

    const FVector AngularAcceleration = (ControlMoment + AeroDamping
        - FVector::CrossProduct(X.AngularVelocityBody, AngularMomentum)) / Inertia;

    // Throttle and speed braking aim for the current cruise or turn-speed target.
    const double ThrustMax = AirModel::Positive(S.MaxThrustNewtons, 80000.0, 0.0);

    const double Cruise = AirModel::Positive(S.CruiseSpeedMps, 140.0, 10.0);
    const double TurnBlend = FMath::GetMappedRangeValueClamped(FVector2D(15.0, 55.0), FVector2D(0.0, 1.0),
        FMath::RadiansToDegrees(FMath::Max(FMath::Abs(HeadingError), FMath::Abs(Bank))));
    const bool bTurnSpeedLimited = S.TurnSpeedMps > 0.0 && S.TurnSpeedMps < Cruise;
    const double TargetSpeed = bTurnSpeedLimited ? FMath::Lerp(Cruise, S.TurnSpeedMps, TurnBlend) : Cruise;
    const double SpeedBrake = (bTurnSpeedLimited || S.bUseApproachSpeedBrake)
        ? FMath::Clamp((Speed - TargetSpeed) * (S.bUseApproachSpeedBrake ? 0.65 : 0.25), 0.0, 5.0) : 0.0;
    X.Throttle = FMath::Clamp(Q * Area * Cd / FMath::Max(ThrustMax, 1.0)
        + (TargetSpeed - Speed) * 0.025, 0.0, 1.0);

    const FVector Force = Lift + Drag + SideForce + Forward * (ThrustMax * X.Throttle)
        + FVector(0.0, 0.0, -Mass * G) - AirDirection * (Mass * SpeedBrake);

    FVector Acceleration = Force / Mass;
    if (bAssistCourse && BankFraction > 0.0)
    {
        // Supplement the turn only when the wings are already banking into it.
        const double TurnSign = FMath::Sign(CourseRateRequest);
        const double RemainingTurnAcceleration = FMath::Abs(TurnDemand) * BankFraction
            - FVector::DotProduct(Acceleration, CourseRight) * TurnSign;
        const double Assist = FMath::Clamp(RemainingTurnAcceleration, 0.0, CourseAssistMaxG * G);
        Acceleration += CourseRight * (TurnSign * Assist);
    }
    if (S.bTrackExitGlideSlope && S.bAssistExitAltitude)
    {
        // Compensate for vertical lift lost during a bank or an attitude change.
        const double DesiredVerticalAcceleration = LiftAcceleration - G;
        constexpr double MaxAltitudeAssistG = 0.45;
        Acceleration.Z += FMath::Clamp(DesiredVerticalAcceleration - Acceleration.Z,
            -MaxAltitudeAssistG * G, MaxAltitudeAssistG * G);
    }

    // Integrate motion using the fixed time step.
    X.VelocityMps += Acceleration * Dt;
    if (S.SpeedLimitMps > 0.0) X.VelocityMps = X.VelocityMps.GetClampedToMaxSize(S.SpeedLimitMps);
    X.PositionCm += X.VelocityMps * (Dt * 100.0);
    X.AngularVelocityBody += AngularAcceleration * Dt;

    const double Omega = X.AngularVelocityBody.Size();

    if (Omega > 0.000001)
        X.Orientation = X.Orientation * FQuat(X.AngularVelocityBody / Omega, Omega * Dt);

    X.Orientation.Normalize();
    X.AlphaDegrees = FMath::RadiansToDegrees(Alpha);
    X.bStalled = FMath::Abs(X.AlphaDegrees) > FMath::Clamp(S.StallAngleDegrees, 5.0, 35.0);
    X.LoadFactor = Lift.Size() / (Mass * G);

    return !X.PositionCm.ContainsNaN() && !X.VelocityMps.ContainsNaN()
        && !X.Orientation.ContainsNaN() && !X.AngularVelocityBody.ContainsNaN();
}


