#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameTranslationWidget.generated.h"

// Apply the selected game language whenever a translated screen is opened.
UCLASS(Blueprintable)
class APEX_BARAGGE_API UGameTranslationWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;
};
