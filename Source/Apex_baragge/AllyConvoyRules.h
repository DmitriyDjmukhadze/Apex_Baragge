#pragma once

#include "CoreMinimal.h"

namespace AllyConvoyRules
{
    inline int32 PreviousAlive(const TArray<bool>& Alive, int32 Index)
    {
        for (int32 Previous = Index - 1; Previous >= 0; --Previous)
        {
            if (Alive[Previous]) return Previous;
        }
        return INDEX_NONE;
    }

    inline double AllowedProgress(double FrontProgress, double CenterSpacing)
    {
        return FMath::Max(0.0, FrontProgress - CenterSpacing);
    }
}
