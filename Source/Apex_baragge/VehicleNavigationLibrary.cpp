#include "VehicleNavigationLibrary.h"

#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "NavigationData.h"
#include "NavigationPath.h"
#include "NavigationSystem.h"

namespace VehicleNavigation
{
    constexpr int32 MaxSearchAhead = 64;
    constexpr double MinRepathInterval = 0.25;

    const FVector ProjectionExtent(75.0, 75.0, 500.0);
    const FLinearColor DebugPathColor(0.0f, 0.5f, 1.0f, 1.0f);

    // Reject vector coordinates containing infinities or invalid numeric values.
    bool IsFinitePoint(const FVector& Point)
    {
        return FMath::IsFinite(Point.X)
            && FMath::IsFinite(Point.Y)
            && FMath::IsFinite(Point.Z);
    }


}

// Find a usable path to an upcoming route point.
FVehicleNavigationPlan
UVehicleNavigationLibrary::RebuildVehicleNavigationPath(
    const UObject* WorldContextObject,
    AActor* Vehicle,
    const TArray<FVector>& RoutePoints,
    int32 TargetPointIndex,
    int32 SearchAhead,
    double SwitchMargin,
    double RepathInterval,
    bool bShowDebugPath,
    UNavigationPath* PreviousPath)
{
    FVehicleNavigationPlan Result;
    Result.TargetIndex = TargetPointIndex;

    UWorld* World = GEngine
        ? GEngine->GetWorldFromContextObject(
            WorldContextObject,
            EGetWorldErrorMode::ReturnNull)
        : nullptr;

    if (!World)
    {
        return Result;
    }

    const double SafeInterval = FMath::IsFinite(RepathInterval)
        ? FMath::Max(
            RepathInterval,
            VehicleNavigation::MinRepathInterval)
        : 1.0;

    Result.NextRepathTime =
        World->GetTimeSeconds() + SafeInterval;

    // Управление выполняется на сервере или в одиночной игре.
    if (!IsValid(Vehicle)
        || Vehicle->GetWorld() != World
        || !Vehicle->HasAuthority())
    {
        return Result;
    }

    if (IsValid(PreviousPath))
    {
        PreviousPath->EnableDebugDrawing(
            false,
            VehicleNavigation::DebugPathColor);
    }

    if (!RoutePoints.IsValidIndex(TargetPointIndex))
    {
        return Result;
    }

    UNavigationSystemV1* NavSystem =
        FNavigationSystem::GetCurrent<UNavigationSystemV1>(World);

    ANavigationData* NavData = NavSystem
        ? NavSystem->GetDefaultNavDataInstance(
            FNavigationSystem::DontCreate)
        : nullptr;

    if (!NavData)
    {
        return Result;
    }

    // Находим положение машины на навигационной поверхности.
    const FVector VehicleLocation = Vehicle->GetActorLocation();
    FNavLocation ProjectedStart;

    if (!VehicleNavigation::IsFinitePoint(VehicleLocation)
        || !NavSystem->ProjectPointToNavigation(
            VehicleLocation,
            ProjectedStart,
            VehicleNavigation::ProjectionExtent,
            NavData)
        || !VehicleNavigation::IsFinitePoint(
            ProjectedStart.Location))
    {
        return Result;
    }

    // Limit the candidate search to valid upcoming route points.
    const int32 SafeLookAhead = FMath::Clamp(
        SearchAhead,
        0,
        VehicleNavigation::MaxSearchAhead);

    const int32 LastCandidate = TargetPointIndex
        + FMath::Min(
            SafeLookAhead,
            RoutePoints.Num() - 1 - TargetPointIndex);

    const double SafeMargin = FMath::IsFinite(SwitchMargin)
        ? FMath::Max(SwitchMargin, 0.0)
        : 0.0;

    // Проверяем текущую цель и несколько следующих точек.
    for (int32 CandidateIndex = TargetPointIndex;
        CandidateIndex <= LastCandidate;
        ++CandidateIndex)
    {
        const FVector& Goal = RoutePoints[CandidateIndex];
        FNavLocation ProjectedGoal;

        if (!VehicleNavigation::IsFinitePoint(Goal)
            || !NavSystem->ProjectPointToNavigation(
                Goal,
                ProjectedGoal,
                VehicleNavigation::ProjectionExtent,
                NavData)
            || !VehicleNavigation::IsFinitePoint(
                ProjectedGoal.Location))
        {
            continue;
        }

        UNavigationPath* Candidate =
            UNavigationSystemV1::FindPathToLocationSynchronously(
                World,
                ProjectedStart.Location,
                ProjectedGoal.Location,
                NavData,
                nullptr);

        // Частичный путь, заканчивающийся перед преградой,
        // не считаем полноценным объездом.
        if (!IsValid(Candidate)
            || !Candidate->IsValid()
            || Candidate->IsPartial()
            || Candidate->PathPoints.Num() < 2)
        {
            continue;
        }

        bool bFinitePath = true;

        for (const FVector& Point : Candidate->PathPoints)
        {
            if (!VehicleNavigation::IsFinitePoint(Point))
            {
                bFinitePath = false;
                break;
            }
        }

        const double CandidateLength =
            Candidate->GetPathLength();

        if (!bFinitePath
            || !FMath::IsFinite(CandidateLength)
            || CandidateLength < 0.0)
        {
            continue;
        }

        // Следующая точка заменяет текущего кандидата,
        // только если путь до неё заметно короче.
        if (!IsValid(Result.Path.Get())
            || CandidateLength + SafeMargin < Result.PathLength)
        {
            Result.Path = Candidate;
            Result.PathLength = CandidateLength;
            Result.TargetIndex = CandidateIndex;
        }
    }

    if (IsValid(Result.Path.Get()))
    {
        Result.Points = Result.Path->PathPoints;

        // Первая точка пути — текущее положение машины.
        Result.PointIndex = 1;
        Result.bHasPath = true;

        Result.Path->EnableDebugDrawing(
            bShowDebugPath,
            VehicleNavigation::DebugPathColor);
    }

    return Result;
}