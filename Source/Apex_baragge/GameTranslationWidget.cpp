#include "GameTranslationWidget.h"
#include "GameTranslationsFunctionLibrary.h"

void UGameTranslationWidget::NativeConstruct()
{
    Super::NativeConstruct();
    UGameTranslationsFunctionLibrary::ApplyWidgetTranslations(this);
}
