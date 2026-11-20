#include "TrackedDriveLibrary.h"
#include "Components/PrimitiveComponent.h"

namespace TrackedDrive::Private
{
    struct FForceFrame
    {
        FVector Forward = FVector::ForwardVector;
        FVector CenterOfMass = FVector::ZeroVector;
        double Mass = 1000.0;
    };

    struct FForceInput
    {
        FVector GroundNormal = FVector::UpVector;
        FVector ContactPoint = FVector::ZeroVector;
        FVector CenterVelocity = FVector::ZeroVector;
        FVector PointVelocity = FVector::ZeroVector;
        double DeltaSeconds = 1.0 / 60.0;
        bool bForwardHeld = false;
        bool bReverseHeld = false;
        double SteerInput = 0.0;
        double MaxForwardSpeed = 1800.0;
        double MaxReverseSpeed = 600.0;
        double MaxTurnSpeed = 30.0;
    };

    FVector CalculateForce(const FForceFrame& Frame, const FForceInput& Input,
        const FTrackedDriveForceSettings& Settings);
}

namespace TrackedDrive::Private
{
    // Calculate traction-limited drive, steering, and lateral grip forces for one track.
    // Drive, steering and lateral grip share a single traction limit.
    FVector CalculateForce(const FForceFrame& Frame, const FForceInput& In,
        const FTrackedDriveForceSettings& S)
    {
        if (Frame.Forward.ContainsNaN() || Frame.CenterOfMass.ContainsNaN()
            || In.GroundNormal.ContainsNaN() || In.ContactPoint.ContainsNaN()
            || In.CenterVelocity.ContainsNaN() || In.PointVelocity.ContainsNaN()
            || !FMath::IsFinite(Frame.Mass) || Frame.Mass <= 0.0
            || !FMath::IsFinite(In.DeltaSeconds) || In.DeltaSeconds <= 0.0)
        {
            return FVector::ZeroVector;
        }

        const double Scalars[] = {
            In.SteerInput, In.MaxForwardSpeed, In.MaxReverseSpeed, In.MaxTurnSpeed,
            S.ForwardAcceleration, S.ReverseAcceleration, S.BrakeAcceleration,
            S.DriveResponse, S.SteeringResponse, S.LateralGripResponse,
            S.CoastResponse, S.CombinedBrakeResponse, S.TractionCoefficient,
            S.GravityAcceleration, S.ReverseSteeringThreshold
        };
        for (const double Value : Scalars)
        {
            if (!FMath::IsFinite(Value))
            {
                return FVector::ZeroVector;
            }
        }

        // Resolve directions on the contact surface.
        const FVector Normal = In.GroundNormal.GetSafeNormal(0.0001);
        const FVector Forward = FVector::VectorPlaneProject(Frame.Forward, Normal).GetSafeNormal(0.0001);
        const FVector Right = FVector::CrossProduct(Normal, Forward).GetSafeNormal(0.0001);
        if (Normal.IsNearlyZero() || Forward.IsNearlyZero() || Right.IsNearlyZero())
        {
            return FVector::ZeroVector;
        }

        const double GainLimit = 0.5 / FMath::Max(In.DeltaSeconds, 0.001);
        const double DriveGain = FMath::Min(FMath::Max(S.DriveResponse, 0.0), GainLimit);
        const double SteeringGain = FMath::Min(FMath::Max(S.SteeringResponse, 0.0), GainLimit);
        const double GripGain = FMath::Min(FMath::Max(S.LateralGripResponse, 0.0), GainLimit);
        const double CenterSpeed = FVector::DotProduct(In.CenterVelocity, Forward);
        const double TrackSpeed = FVector::DotProduct(In.PointVelocity, Forward);
        const double SideSpeed = FVector::DotProduct(In.PointVelocity, Right);
        const double Brake = FMath::Max(S.BrakeAcceleration, 0.0);
        const double ReverseThreshold = FMath::Max(S.ReverseSteeringThreshold, 0.0);

        // Forward drive, reverse and braking.
        double DriveAcceleration;
        if (In.bForwardHeld && !In.bReverseHeld)
        {
            DriveAcceleration = FMath::Clamp(
                (FMath::Max(In.MaxForwardSpeed, 0.0) - CenterSpeed) * DriveGain,
                -Brake, FMath::Max(S.ForwardAcceleration, 0.0));
        }
        else if (In.bReverseHeld && !In.bForwardHeld)
        {
            const double ReverseLimit = CenterSpeed > ReverseThreshold
                ? Brake : FMath::Max(S.ReverseAcceleration, 0.0);
            DriveAcceleration = FMath::Clamp(
                (-FMath::Max(In.MaxReverseSpeed, 0.0) - CenterSpeed) * DriveGain,
                -ReverseLimit, Brake);
        }
        else
        {
            const double Response = In.bForwardHeld && In.bReverseHeld
                ? FMath::Max(S.CombinedBrakeResponse, 0.0) : FMath::Max(S.CoastResponse, 0.0);
            DriveAcceleration = FMath::Clamp(-CenterSpeed * Response, -Brake, Brake);
        }

        // Steering demand and lateral grip.
        double Steering = FMath::Clamp(In.SteerInput, -1.0, 1.0);
        if (FVector::DotProduct(In.CenterVelocity, Frame.Forward) < -ReverseThreshold)
        {
            Steering = -Steering;
        }
        const double DesiredYawRate = FMath::DegreesToRadians(
            Steering * FMath::Max(In.MaxTurnSpeed, 0.0));
        const double TrackLever = FVector::DotProduct(In.ContactPoint - Frame.CenterOfMass, Right);
        const double DesiredRelativeTrackSpeed = -DesiredYawRate * TrackLever;
        const double SteeringAcceleration =
            (DesiredRelativeTrackSpeed - (TrackSpeed - CenterSpeed)) * SteeringGain;

        const double Gravity = FMath::Max(S.GravityAcceleration, 0.0);
        const double ForwardAcceleration = DriveAcceleration + SteeringAcceleration + Gravity * Forward.Z;
        const double SideAcceleration = -SideSpeed * GripGain + Gravity * Right.Z;
        const FVector RequestedAcceleration = Forward * ForwardAcceleration + Right * SideAcceleration;

        // Drive, steering, side grip and slope compensation share ONE traction budget.
        const double Limit = FMath::Max(S.TractionCoefficient, 0.0) * Gravity * FMath::Max(Normal.Z, 0.0);
        const FVector Acceleration = RequestedAcceleration.GetClampedToMaxSize(Limit);
        const FVector Force = Acceleration * (FMath::Max(Frame.Mass, 0.001) * 0.5);
        return Force.ContainsNaN() ? FVector::ZeroVector : Force;
    }


}

// Calculate the force applied at one track contact.
// The caller applies the returned force to the physics body.
FVector UTrackedDriveLibrary::CalculateGroundTrackForce(
    UPrimitiveComponent* Body, const FVector& GroundNormal, const FVector& ContactPoint,
    const FVector& CenterVelocity, const FVector& PointVelocity, double DeltaSeconds,
    bool bForwardHeld, bool bReverseHeld, double SteerInput,
    double MaxForwardSpeed, double MaxReverseSpeed, double MaxTurnSpeed,
    const FTrackedDriveForceSettings& Settings)
{
    if (!IsValid(Body))
    {
        return FVector::ZeroVector;
    }

    TrackedDrive::Private::FForceFrame Frame;
    Frame.Forward = Body->GetForwardVector();
    Frame.CenterOfMass = Body->GetCenterOfMass();
    Frame.Mass = Body->GetMass();

    TrackedDrive::Private::FForceInput Input;
    Input.GroundNormal = GroundNormal;
    Input.ContactPoint = ContactPoint;
    Input.CenterVelocity = CenterVelocity;
    Input.PointVelocity = PointVelocity;
    Input.DeltaSeconds = DeltaSeconds;
    Input.bForwardHeld = bForwardHeld;
    Input.bReverseHeld = bReverseHeld;
    Input.SteerInput = SteerInput;
    Input.MaxForwardSpeed = MaxForwardSpeed;
    Input.MaxReverseSpeed = MaxReverseSpeed;
    Input.MaxTurnSpeed = MaxTurnSpeed;
    return TrackedDrive::Private::CalculateForce(Frame, Input, Settings);
}

