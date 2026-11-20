#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UObject/StructOnScope.h"
#include "UObject/UnrealType.h"

// Adapter to the existing BP_AllyVehicleBase driving functions and controller route.
namespace AllyVehicleBridge
{
    // Invoke the Blueprint drive command using validated reflection parameters.
    // The reflected function and its argument types are checked before ProcessEvent is called.
    inline bool Drive(AActor* Vehicle, double Direction, double Steer, bool bBrake)
    {
        if (!IsValid(Vehicle)) return false;

        UFunction* Function = Vehicle->FindFunction(TEXT("SetDriveCommand"));
        if (!Function) return false;

        FNumericProperty* DirectionProperty = FindFProperty<FNumericProperty>(Function, TEXT("DriveDirection"));
        FNumericProperty* SteerProperty = FindFProperty<FNumericProperty>(Function, TEXT("Steer"));
        FBoolProperty* BrakeProperty = FindFProperty<FBoolProperty>(Function, TEXT("Brake"));
        if (!DirectionProperty || !SteerProperty || !BrakeProperty
            || !DirectionProperty->IsFloatingPoint() || !SteerProperty->IsFloatingPoint()) return false;

        FStructOnScope Parameters(Function);
        DirectionProperty->SetFloatingPointPropertyValue(
            DirectionProperty->ContainerPtrToValuePtr<void>(Parameters.GetStructMemory()), Direction);
        SteerProperty->SetFloatingPointPropertyValue(
            SteerProperty->ContainerPtrToValuePtr<void>(Parameters.GetStructMemory()), Steer);
        BrakeProperty->SetPropertyValue_InContainer(Parameters.GetStructMemory(), bBrake);
        Vehicle->ProcessEvent(Function, Parameters.GetStructMemory());
        return true;
    }


    // Read the vehicle Blueprint MaxSpeed numeric property.
    inline double GetSpeedLimit(AActor* Vehicle)
    {
        if (!IsValid(Vehicle)) return 0.0;

        const FNumericProperty* Property = FindFProperty<FNumericProperty>(Vehicle->GetClass(), TEXT("MaxSpeed"));
        return Property && Property->IsFloatingPoint()
            ? Property->GetFloatingPointPropertyValue(Property->ContainerPtrToValuePtr<void>(Vehicle)) : 0.0;
    }


    // Write the vehicle Blueprint MaxSpeed numeric property.
    inline void SetSpeedLimit(AActor* Vehicle, double Speed)
    {
        if (!IsValid(Vehicle)) return;

        const FNumericProperty* Property = FindFProperty<FNumericProperty>(Vehicle->GetClass(), TEXT("MaxSpeed"));
        if (Property && Property->IsFloatingPoint())
        {
            Property->SetFloatingPointPropertyValue(Property->ContainerPtrToValuePtr<void>(Vehicle), Speed);
        }
    }


    // Read and validate Blueprint RoutePoints through Unreal reflection.
    // Invalid points are rejected and consecutive duplicates are removed.
    inline bool ReadRoute(UObject* Controller, TArray<FVector>& Points)
    {
        if (!IsValid(Controller)) return false;

        const FArrayProperty* Property = FindFProperty<FArrayProperty>(Controller->GetClass(), TEXT("RoutePoints"));
        const FStructProperty* Element = Property ? CastField<FStructProperty>(Property->Inner) : nullptr;
        if (!Element || Element->Struct != TBaseStructure<FVector>::Get()) return false;

        FScriptArrayHelper Values(Property, Property->ContainerPtrToValuePtr<void>(Controller));
        if (Values.Num() < 2) return false;

        TArray<FVector> Result;
        for (int32 Index = 0; Index < Values.Num(); ++Index)
        {
            const FVector Point = *reinterpret_cast<const FVector*>(Values.GetRawPtr(Index));
            if (Point.ContainsNaN()) return false;

            if (Result.IsEmpty() || !Point.Equals(Result.Last(), 1.0)) Result.Add(Point);
        }
        if (Result.Num() < 2) return false;

        Points = MoveTemp(Result);
        return true;
    }


}
