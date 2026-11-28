// Fill out your copyright notice in the Description page of Project Settings.


#include "GameTranslationsFunctionLibrary.h"
#include "Blueprint/WidgetTree.h"
#include "Components/TextBlock.h"
#include "Components/InputKeySelector.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "UObject/UObjectIterator.h"


int32 UGameTranslationsFunctionLibrary::LanguageNum = 1;


void UGameTranslationsFunctionLibrary::TranslationIndex(FName Language)
{
	if (Language == FName(TEXT("EN"))) LanguageNum = 1;

	else if (Language == FName(TEXT("RU"))) LanguageNum = 2;

	else if (Language == FName(TEXT("FR"))) LanguageNum = 3;

	else if (Language == FName(TEXT("LV"))) LanguageNum = 4;

	else if (Language == FName(TEXT("ZH"))) LanguageNum = 5;

	else if (Language == FName(TEXT("ES"))) LanguageNum = 6;

}

void UGameTranslationsFunctionLibrary::Menu_Play(FText& Play, FText& Settings, FText& Exit)
{
	switch (LanguageNum)
	{
	case 2: // RU
		Play = FText::FromString(TEXT("Играть"));
		Settings = FText::FromString(TEXT("Настройки"));
		Exit = FText::FromString(TEXT("Выход"));
		break;

	case 3: // FR
		Play = FText::FromString(TEXT("Jouer"));
		Settings = FText::FromString(TEXT("Paramètres"));
		Exit = FText::FromString(TEXT("Quitter"));
		break;

	case 4: // LV
		Play = FText::FromString(TEXT("Spēlēt"));
		Settings = FText::FromString(TEXT("Iestatījumi"));
		Exit = FText::FromString(TEXT("Iziet"));
		break;

	case 5: // ZH
		Play = FText::FromString(TEXT("开始游戏"));
		Settings = FText::FromString(TEXT("设置"));
		Exit = FText::FromString(TEXT("退出"));
		break;

	case 6: // ES
		Play = FText::FromString(TEXT("Jugar"));
		Settings = FText::FromString(TEXT("Ajustes"));
		Exit = FText::FromString(TEXT("Salir"));
		break;

	default: // EN
		Play = FText::FromString(TEXT("Play"));
		Settings = FText::FromString(TEXT("Settings"));
		Exit = FText::FromString(TEXT("Exit"));
		break;
	}
}


void UGameTranslationsFunctionLibrary::Menu_Settings(FText& Audio, FText& Controls, FText& Display, FText& Language)
{
	switch (LanguageNum)
	{
	case 2: // RU
		Audio = FText::FromString(TEXT("Звук"));
		Controls = FText::FromString(TEXT("Управление"));
		Display = FText::FromString(TEXT("Экран"));
		Language = FText::FromString(TEXT("Язык"));
		break;

	case 3: // FR
		Audio = FText::FromString(TEXT("Audio"));
		Controls = FText::FromString(TEXT("Commandes"));
		Display = FText::FromString(TEXT("Affichage"));
		Language = FText::FromString(TEXT("Langue"));
		break;

	case 4: // LV
		Audio = FText::FromString(TEXT("Skaņa"));
		Controls = FText::FromString(TEXT("Vadība"));
		Display = FText::FromString(TEXT("Ekrāns"));
		Language = FText::FromString(TEXT("Valoda"));
		break;

	case 5: // ZH
		Audio = FText::FromString(TEXT("音频"));
		Controls = FText::FromString(TEXT("操作"));
		Display = FText::FromString(TEXT("显示"));
		Language = FText::FromString(TEXT("语言"));
		break;

	case 6: // ES
		Audio = FText::FromString(TEXT("Audio"));
		Controls = FText::FromString(TEXT("Controles"));
		Display = FText::FromString(TEXT("Pantalla"));
		Language = FText::FromString(TEXT("Idioma"));
		break;

	default: // EN
		Audio = FText::FromString(TEXT("Audio"));
		Controls = FText::FromString(TEXT("Controls"));
		Display = FText::FromString(TEXT("Display"));
		Language = FText::FromString(TEXT("Language"));
		break;
	}
}

void UGameTranslationsFunctionLibrary::Menu_Settings_Controls(FText& ScopeZoom, FText& FireCannon, FText& LaunchMissile, FText& MoveForward, FText& TurnLeft, FText& TurnRight, FText& Reload, FText& Brake, FText& SwitchCamera_ZoomIn, FText& Aim, FText& FreeLook, FText& LockTarget)
{
	switch (LanguageNum)
	{
	case 2: // RU
		ScopeZoom = FText::FromString(TEXT("Приближение прицела"));
		FireCannon = FText::FromString(TEXT("Огонь из пушки"));
		LaunchMissile = FText::FromString(TEXT("Пуск ракеты"));
		MoveForward = FText::FromString(TEXT("Движение вперёд"));
		TurnLeft = FText::FromString(TEXT("Поворот налево"));
		TurnRight = FText::FromString(TEXT("Поворот направо"));
		Reload = FText::FromString(TEXT("Перезарядка"));
		Brake = FText::FromString(TEXT("Тормоз"));
		SwitchCamera_ZoomIn = FText::FromString(TEXT("Смена камеры / Приближение"));
		Aim = FText::FromString(TEXT("Прицеливание"));
		FreeLook = FText::FromString(TEXT("Свободный обзор"));
		LockTarget = FText::FromString(TEXT("Захват цели"));
		break;

	case 3: // FR
		ScopeZoom = FText::FromString(TEXT("Zoom de la lunette"));
		FireCannon = FText::FromString(TEXT("Tirer au canon"));
		LaunchMissile = FText::FromString(TEXT("Lancer un missile"));
		MoveForward = FText::FromString(TEXT("Avancer"));
		TurnLeft = FText::FromString(TEXT("Tourner à gauche"));
		TurnRight = FText::FromString(TEXT("Tourner à droite"));
		Reload = FText::FromString(TEXT("Recharger"));
		Brake = FText::FromString(TEXT("Freiner"));
		SwitchCamera_ZoomIn = FText::FromString(TEXT("Changer de caméra / Zoomer"));
		Aim = FText::FromString(TEXT("Viser"));
		FreeLook = FText::FromString(TEXT("Vue libre"));
		LockTarget = FText::FromString(TEXT("Verrouiller la cible"));
		break;

	case 4: // LV
		ScopeZoom = FText::FromString(TEXT("Tēmēkļa tālummaiņa"));
		FireCannon = FText::FromString(TEXT("Šaut ar lielgabalu"));
		LaunchMissile = FText::FromString(TEXT("Palaist raķeti"));
		MoveForward = FText::FromString(TEXT("Braukt uz priekšu"));
		TurnLeft = FText::FromString(TEXT("Pagriezties pa kreisi"));
		TurnRight = FText::FromString(TEXT("Pagriezties pa labi"));
		Reload = FText::FromString(TEXT("Pārlādēt"));
		Brake = FText::FromString(TEXT("Bremzēt"));
		SwitchCamera_ZoomIn = FText::FromString(TEXT("Mainīt kameru / Tuvināt"));
		Aim = FText::FromString(TEXT("Tēmēt"));
		FreeLook = FText::FromString(TEXT("Brīvais skats"));
		LockTarget = FText::FromString(TEXT("Fiksēt mērķi"));
		break;

	case 5: // ZH
		ScopeZoom = FText::FromString(TEXT("瞄准镜缩放"));
		FireCannon = FText::FromString(TEXT("机炮射击"));
		LaunchMissile = FText::FromString(TEXT("发射导弹"));
		MoveForward = FText::FromString(TEXT("前进"));
		TurnLeft = FText::FromString(TEXT("左转"));
		TurnRight = FText::FromString(TEXT("右转"));
		Reload = FText::FromString(TEXT("装填弹药"));
		Brake = FText::FromString(TEXT("刹车"));
		SwitchCamera_ZoomIn = FText::FromString(TEXT("切换视角 / 放大"));
		Aim = FText::FromString(TEXT("瞄准"));
		FreeLook = FText::FromString(TEXT("自由观察"));
		LockTarget = FText::FromString(TEXT("锁定目标"));
		break;

	case 6: // ES
		ScopeZoom = FText::FromString(TEXT("Zoom de la mira"));
		FireCannon = FText::FromString(TEXT("Disparar cañón"));
		LaunchMissile = FText::FromString(TEXT("Lanzar misil"));
		MoveForward = FText::FromString(TEXT("Avanzar"));
		TurnLeft = FText::FromString(TEXT("Girar a la izquierda"));
		TurnRight = FText::FromString(TEXT("Girar a la derecha"));
		Reload = FText::FromString(TEXT("Recargar"));
		Brake = FText::FromString(TEXT("Frenar"));
		SwitchCamera_ZoomIn = FText::FromString(TEXT("Cambiar cámara / Acercar"));
		Aim = FText::FromString(TEXT("Apuntar"));
		FreeLook = FText::FromString(TEXT("Vista libre"));
		LockTarget = FText::FromString(TEXT("Fijar objetivo"));
		break;

	default: // EN
		ScopeZoom = FText::FromString(TEXT("Scope zoom"));
		FireCannon = FText::FromString(TEXT("Fire cannon"));
		LaunchMissile = FText::FromString(TEXT("Launch missile"));
		MoveForward = FText::FromString(TEXT("Move forward"));
		TurnLeft = FText::FromString(TEXT("Turn left"));
		TurnRight = FText::FromString(TEXT("Turn right"));
		Reload = FText::FromString(TEXT("Reload"));
		Brake = FText::FromString(TEXT("Brake"));
		SwitchCamera_ZoomIn = FText::FromString(TEXT("Switch camera / Zoom in"));
		Aim = FText::FromString(TEXT("Aim"));
		FreeLook = FText::FromString(TEXT("Free look"));
		LockTarget = FText::FromString(TEXT("Lock target"));
		break;

	}
}


void UGameTranslationsFunctionLibrary::Mission_Result(EGameMissionResult Result, FText& MissionEnd, FText& Reason)
{
	switch (LanguageNum)
	{
	case 2: // RU
		switch (Result)
		{
		case EGameMissionResult::PartialVictory:
			MissionEnd = FText::FromString(TEXT("ЧАСТИЧНАЯ ПОБЕДА"));
			Reason = FText::FromString(TEXT("Вы выжили и сопроводили уцелевших союзников в безопасную зону"));
			break;
		case EGameMissionResult::FullVictory:
			MissionEnd = FText::FromString(TEXT("ПОЛНАЯ ПОБЕДА"));
			Reason = FText::FromString(TEXT("Вы выжили и сопроводили всех союзников в безопасную зону. Потерь среди союзников нет"));
			break;
		default: // Defeat
			MissionEnd = FText::FromString(TEXT("МИССИЯ ПРОВАЛЕНА"));
			Reason = FText::FromString(TEXT("Задачи миссии не выполнены"));
			break;
		}
		break;

	case 3: // FR
		switch (Result)
		{
		case EGameMissionResult::PartialVictory:
			MissionEnd = FText::FromString(TEXT("VICTOIRE PARTIELLE"));
			Reason = FText::FromString(TEXT("Vous avez survécu et escorté les unités alliées restantes jusqu’à la zone sécurisée"));
			break;
		case EGameMissionResult::FullVictory:
			MissionEnd = FText::FromString(TEXT("VICTOIRE TOTALE"));
			Reason = FText::FromString(TEXT("Vous avez survécu et escorté toutes les unités alliées jusqu’à la zone sécurisée. Aucune unité alliée n’a été perdue"));
			break;
		default: // Defeat
			MissionEnd = FText::FromString(TEXT("ÉCHEC DE LA MISSION"));
			Reason = FText::FromString(TEXT("Les objectifs de la mission n’ont pas été atteints"));
			break;
		}
		break;

	case 4: // LV
		switch (Result)
		{
		case EGameMissionResult::PartialVictory:
			MissionEnd = FText::FromString(TEXT("DAĻĒJA UZVARA"));
			Reason = FText::FromString(TEXT("Jūs izdzīvojāt un pavadījāt atlikušās sabiedroto vienības līdz drošajai zonai"));
			break;
		case EGameMissionResult::FullVictory:
			MissionEnd = FText::FromString(TEXT("PILNĪGA UZVARA"));
			Reason = FText::FromString(TEXT("Jūs izdzīvojāt un pavadījāt visas sabiedroto vienības līdz drošajai zonai. Neviena sabiedroto vienība netika zaudēta"));
			break;
		default: // Defeat
			MissionEnd = FText::FromString(TEXT("MISIJA NEIZDEVĀS"));
			Reason = FText::FromString(TEXT("Misijas mērķi netika sasniegti"));
			break;
		}
		break;

	case 5: // ZH
		switch (Result)
		{
		case EGameMissionResult::PartialVictory:
			MissionEnd = FText::FromString(TEXT("部分胜利"));
			Reason = FText::FromString(TEXT("你幸存下来，并护送剩余的友军单位抵达了安全区。"));
			break;
		case EGameMissionResult::FullVictory:
			MissionEnd = FText::FromString(TEXT("完全胜利"));
			Reason = FText::FromString(TEXT("你幸存下来，并护送所有友军单位抵达了安全区。友军无一损失。"));
			break;
		default: // Defeat
			MissionEnd = FText::FromString(TEXT("任务失败"));
			Reason = FText::FromString(TEXT("未能完成任务目标。"));
			break;
		}
		break;

	case 6: // ES
		switch (Result)
		{
		case EGameMissionResult::PartialVictory:
			MissionEnd = FText::FromString(TEXT("VICTORIA PARCIAL"));
			Reason = FText::FromString(TEXT("Sobreviviste y escoltaste a las unidades aliadas restantes hasta la zona segura"));
			break;
		case EGameMissionResult::FullVictory:
			MissionEnd = FText::FromString(TEXT("VICTORIA TOTAL"));
			Reason = FText::FromString(TEXT("Sobreviviste y escoltaste a todas las unidades aliadas hasta la zona segura. No se perdió ninguna unidad aliada"));
			break;
		default: // Defeat
			MissionEnd = FText::FromString(TEXT("MISIÓN FALLIDA"));
			Reason = FText::FromString(TEXT("No se completaron los objetivos de la misión"));
			break;
		}
		break;

	default: // EN
		switch (Result)
		{
		case EGameMissionResult::PartialVictory:
			MissionEnd = FText::FromString(TEXT("PARTIAL VICTORY"));
			Reason = FText::FromString(TEXT("You survived and escorted the remaining allied units to safety"));
			break;
		case EGameMissionResult::FullVictory:
			MissionEnd = FText::FromString(TEXT("FULL VICTORY"));
			Reason = FText::FromString(TEXT("You survived and escorted all allied units to safety. No allied units were lost"));
			break;
		default: // Defeat
			MissionEnd = FText::FromString(TEXT("MISSION FAILED"));
			Reason = FText::FromString(TEXT("The mission objectives were not completed"));
			break;
		}
		break;

	}
}


namespace
{
    struct FManualGameText
    {
        FString Values[6]; // EN, RU, FR, LV, ZH, ES
    };

    // Edit phrases here; the existing grouped functions remain available to Blueprint.
    const TArray<FManualGameText>& ManualGameTexts()
    {
        static const TArray<FManualGameText> Rows = {
            {{TEXT("APEX BARRAGE"), TEXT("APEX BARRAGE"), TEXT("APEX BARRAGE"), TEXT("APEX BARRAGE"), TEXT("APEX BARRAGE"), TEXT("APEX BARRAGE")}},
            {{TEXT("Aim"), TEXT("Прицеливание"), TEXT("Viser"), TEXT("Tēmēt"), TEXT("瞄准"), TEXT("Apuntar")}},
            {{TEXT("Apply"), TEXT("Применить"), TEXT("Appliquer"), TEXT("Lietot"), TEXT("应用"), TEXT("Aplicar")}},
            {{TEXT("Audio"), TEXT("Звук"), TEXT("Audio"), TEXT("Skaņa"), TEXT("音频"), TEXT("Audio")}},
            {{TEXT("Back"), TEXT("Назад"), TEXT("Retour"), TEXT("Atpakaļ"), TEXT("返回"), TEXT("Volver")}},
            {{TEXT("Borderless (Desktop Resolution)"), TEXT("Без рамки (разрешение рабочего стола)"), TEXT("Sans bordure (résolution du bureau)"), TEXT("Bez apmalēm (darbvirsmas izšķirtspēja)"), TEXT("无边框（桌面分辨率）"), TEXT("Sin bordes (resolución del escritorio)")}},
            {{TEXT("Brake"), TEXT("Тормоз"), TEXT("Freiner"), TEXT("Bremzēt"), TEXT("刹车"), TEXT("Frenar")}},
            {{TEXT("CONTROLS:"), TEXT("УПРАВЛЕНИЕ:"), TEXT("COMMANDES :"), TEXT("VADĪBA:"), TEXT("操作："), TEXT("CONTROLES:")}},
            {{TEXT("Click Apply to save volume settings."), TEXT("Нажмите «Применить», чтобы сохранить громкость."), TEXT("Cliquez sur Appliquer pour enregistrer le volume."), TEXT("Nospiediet Lietot, lai saglabātu skaļuma iestatījumus."), TEXT("点击“应用”保存音量设置。"), TEXT("Pulsa Aplicar para guardar el volumen.")}},
            {{TEXT("Click Apply to save your bindings."), TEXT("Нажмите «Применить», чтобы сохранить назначение клавиш."), TEXT("Cliquez sur Appliquer pour enregistrer les touches."), TEXT("Nospiediet Lietot, lai saglabātu taustiņu piesaistes."), TEXT("点击“应用”保存按键设置。"), TEXT("Pulsa Aplicar para guardar las teclas.")}},
            {{TEXT("Click Apply to save your changes."), TEXT("Нажмите «Применить», чтобы сохранить изменения."), TEXT("Cliquez sur Appliquer pour enregistrer les modifications."), TEXT("Nospiediet Lietot, lai saglabātu izmaiņas."), TEXT("点击“应用”保存更改。"), TEXT("Pulsa Aplicar para guardar los cambios.")}},
            {{TEXT("Click Apply to save your language."), TEXT("Нажмите «Применить», чтобы сохранить язык."), TEXT("Cliquez sur Appliquer pour enregistrer la langue."), TEXT("Nospiediet Lietot, lai saglabātu valodu."), TEXT("点击“应用”保存语言设置。"), TEXT("Pulsa Aplicar para guardar el idioma.")}},
            {{TEXT("Click a binding, then press a key. Esc cancels. Defaults are on the right."), TEXT("Выберите действие и нажмите клавишу. Esc — отмена. Справа указаны исходные клавиши."), TEXT("Cliquez sur une commande, puis appuyez sur une touche. Échap annule. Les touches par défaut sont à droite."), TEXT("Izvēlieties piesaisti un nospiediet taustiņu. Esc atceļ. Noklusējuma taustiņi redzami labajā pusē."), TEXT("点击按键绑定，然后按下新按键。Esc 取消。右侧显示默认按键。"), TEXT("Selecciona una acción y pulsa una tecla. Esc cancela. Las teclas predeterminadas aparecen a la derecha.")}},
            {{TEXT("Confirm display changes within 15 seconds."), TEXT("Подтвердите настройки экрана в течение 15 секунд."), TEXT("Confirmez l'affichage dans les 15 secondes."), TEXT("Apstipriniet ekrāna izmaiņas 15 sekunžu laikā."), TEXT("请在15秒内确认显示设置。"), TEXT("Confirma los cambios de pantalla en 15 segundos.")}},
            {{TEXT("Controls"), TEXT("Управление"), TEXT("Commandes"), TEXT("Vadība"), TEXT("操作"), TEXT("Controles")}},
            {{TEXT("Controls Help"), TEXT("Подсказки управления"), TEXT("Aide aux commandes"), TEXT("Vadības palīdzība"), TEXT("操作帮助"), TEXT("Ayuda de controles")}},
            {{TEXT("Could not open the main menu."), TEXT("Не удалось открыть главное меню."), TEXT("Impossible d'ouvrir le menu principal."), TEXT("Neizdevās atvērt galveno izvēlni."), TEXT("无法打开主菜单。"), TEXT("No se pudo abrir el menú principal.")}},
            {{TEXT("Could not save settings."), TEXT("Не удалось сохранить настройки."), TEXT("Impossible d'enregistrer les paramètres."), TEXT("Neizdevās saglabāt iestatījumus."), TEXT("无法保存设置。"), TEXT("No se pudieron guardar los ajustes.")}},
            {{TEXT("Current: {0}"), TEXT("Текущее: {0}"), TEXT("Actuel : {0}"), TEXT("Pašreizējais: {0}"), TEXT("当前：{0}"), TEXT("Actual: {0}")}},
            {{TEXT("Display"), TEXT("Экран"), TEXT("Affichage"), TEXT("Ekrāns"), TEXT("显示"), TEXT("Pantalla")}},
            {{TEXT("Effects Volume"), TEXT("Громкость эффектов"), TEXT("Volume des effets"), TEXT("Efektu skaļums"), TEXT("音效音量"), TEXT("Volumen de efectos")}},
            {{TEXT("Exit"), TEXT("Выход"), TEXT("Quitter"), TEXT("Iziet"), TEXT("退出"), TEXT("Salir")}},
            {{TEXT("FULL VICTORY"), TEXT("ПОЛНАЯ ПОБЕДА"), TEXT("VICTOIRE TOTALE"), TEXT("PILNĪGA UZVARA"), TEXT("完全胜利"), TEXT("VICTORIA TOTAL")}},
            {{TEXT("Fire Cannon"), TEXT("Огонь из пушки"), TEXT("Tirer au canon"), TEXT("Šaut ar lielgabalu"), TEXT("开炮"), TEXT("Disparar el cañón")}},
            {{TEXT("Frame Rate Limit"), TEXT("Ограничение частоты кадров"), TEXT("Limite d'images par seconde"), TEXT("Kadru ātruma ierobežojums"), TEXT("帧率上限"), TEXT("Límite de fotogramas")}},
            {{TEXT("Free Look"), TEXT("Свободный обзор"), TEXT("Vue libre"), TEXT("Brīvais skats"), TEXT("自由观察"), TEXT("Vista libre")}},
            {{TEXT("Fullscreen"), TEXT("Полный экран"), TEXT("Plein écran"), TEXT("Pilnekrāna režīms"), TEXT("全屏"), TEXT("Pantalla completa")}},
            {{TEXT("Graphics Quality"), TEXT("Качество графики"), TEXT("Qualité graphique"), TEXT("Grafikas kvalitāte"), TEXT("画质"), TEXT("Calidad gráfica")}},
            {{TEXT("High"), TEXT("Высокое"), TEXT("Élevée"), TEXT("Augsta"), TEXT("高"), TEXT("Alta")}},
            {{TEXT("Keep"), TEXT("Сохранить"), TEXT("Conserver"), TEXT("Saglabāt"), TEXT("保留"), TEXT("Mantener")}},
            {{TEXT("Keep these display settings?"), TEXT("Сохранить эти настройки экрана?"), TEXT("Conserver ces paramètres d'affichage ?"), TEXT("Vai saglabāt šos ekrāna iestatījumus?"), TEXT("保留这些显示设置？"), TEXT("¿Mantener estos ajustes de pantalla?")}},
            {{TEXT("Keep these display settings? Reverting in {0} seconds."), TEXT("Сохранить эти настройки экрана? Возврат через {0} сек."), TEXT("Conserver cet affichage ? Rétablissement dans {0} secondes."), TEXT("Vai saglabāt šos iestatījumus? Atjaunošana pēc {0} sek."), TEXT("保留这些显示设置？将在{0}秒后还原。"), TEXT("¿Mantener estos ajustes? Se restaurarán en {0} segundos.")}},
            {{TEXT("Key {0} is already in use."), TEXT("Клавиша {0} уже используется."), TEXT("La touche {0} est déjà utilisée."), TEXT("Taustiņš {0} jau tiek izmantots."), TEXT("按键{0}已被使用。"), TEXT("La tecla {0} ya está en uso.")}},
            {{TEXT("LMB"), TEXT("ЛКМ"), TEXT("LMB"), TEXT("LMB"), TEXT("鼠标左键"), TEXT("LMB")}},
            {{TEXT("Label"), TEXT("Надпись"), TEXT("Libellé"), TEXT("Uzraksts"), TEXT("标签"), TEXT("Etiqueta")}},
            {{TEXT("Language"), TEXT("Язык"), TEXT("Langue"), TEXT("Valoda"), TEXT("语言"), TEXT("Idioma")}},
            {{TEXT("Launch Missile"), TEXT("Пуск ракеты"), TEXT("Lancer un missile"), TEXT("Palaist raķeti"), TEXT("发射导弹"), TEXT("Lanzar misil")}},
            {{TEXT("Loading..."), TEXT("Загрузка…"), TEXT("Chargement…"), TEXT("Ielāde…"), TEXT("加载中……"), TEXT("Cargando…")}},
            {{TEXT("Lock Target"), TEXT("Захват цели"), TEXT("Verrouiller la cible"), TEXT("Fiksēt mērķi"), TEXT("锁定目标"), TEXT("Fijar objetivo")}},
            {{TEXT("Low"), TEXT("Низкое"), TEXT("Faible"), TEXT("Zema"), TEXT("低"), TEXT("Baja")}},
            {{TEXT("MISSION FAILED"), TEXT("МИССИЯ ПРОВАЛЕНА"), TEXT("ÉCHEC DE LA MISSION"), TEXT("MISIJA NEIZDEVĀS"), TEXT("任务失败"), TEXT("MISIÓN FALLIDA")}},
            {{TEXT("MMB"), TEXT("СКМ"), TEXT("MMB"), TEXT("MMB"), TEXT("鼠标中键"), TEXT("MMB")}},
            {{TEXT("Main Menu"), TEXT("Главное меню"), TEXT("Menu principal"), TEXT("Galvenā izvēlne"), TEXT("主菜单"), TEXT("Menú principal")}},
            {{TEXT("Main menu class is not assigned."), TEXT("Не назначен класс главного меню."), TEXT("La classe du menu principal n'est pas définie."), TEXT("Nav norādīta galvenās izvēlnes klase."), TEXT("未指定主菜单类。"), TEXT("No se ha asignado la clase del menú principal.")}},
            {{TEXT("Master Volume"), TEXT("Общая громкость"), TEXT("Volume général"), TEXT("Kopējais skaļums"), TEXT("主音量"), TEXT("Volumen general")}},
            {{TEXT("Medium"), TEXT("Среднее"), TEXT("Moyenne"), TEXT("Vidēja"), TEXT("中"), TEXT("Media")}},
            {{TEXT("Missing loading screen"), TEXT("Отсутствует экран загрузки"), TEXT("Écran de chargement introuvable"), TEXT("Trūkst ielādes ekrāna"), TEXT("缺少加载画面"), TEXT("Falta la pantalla de carga")}},
            {{TEXT("Move Backward"), TEXT("Движение назад"), TEXT("Reculer"), TEXT("Braukt atpakaļ"), TEXT("后退"), TEXT("Retroceder")}},
            {{TEXT("Move Forward"), TEXT("Движение вперёд"), TEXT("Avancer"), TEXT("Braukt uz priekšu"), TEXT("前进"), TEXT("Avanzar")}},
            {{TEXT("Music Volume"), TEXT("Громкость музыки"), TEXT("Volume de la musique"), TEXT("Mūzikas skaļums"), TEXT("音乐音量"), TEXT("Volumen de música")}},
            {{TEXT("PARTIAL VICTORY"), TEXT("ЧАСТИЧНАЯ ПОБЕДА"), TEXT("VICTOIRE PARTIELLE"), TEXT("DAĻĒJA UZVARA"), TEXT("部分胜利"), TEXT("VICTORIA PARCIAL")}},
            {{TEXT("Pause"), TEXT("Пауза"), TEXT("Pause"), TEXT("Pauze"), TEXT("暂停"), TEXT("Pausa")}},
            {{TEXT("Play"), TEXT("Играть"), TEXT("Jouer"), TEXT("Spēlēt"), TEXT("开始游戏"), TEXT("Jugar")}},
            {{TEXT("Please wait"), TEXT("Пожалуйста, подождите"), TEXT("Veuillez patienter"), TEXT("Lūdzu, uzgaidiet"), TEXT("请稍候"), TEXT("Espera, por favor")}},
            {{TEXT("Press a key..."), TEXT("Нажмите клавишу…"), TEXT("Appuyez sur une touche…"), TEXT("Nospiediet taustiņu…"), TEXT("请按下一个按键……"), TEXT("Pulsa una tecla…")}},
            {{TEXT("Previous display settings restored."), TEXT("Прежние настройки экрана восстановлены."), TEXT("Les paramètres d'affichage précédents ont été rétablis."), TEXT("Iepriekšējie ekrāna iestatījumi ir atjaunoti."), TEXT("已还原之前的显示设置。"), TEXT("Se han restaurado los ajustes de pantalla anteriores.")}},
            {{TEXT("Protect the allied convoy!"), TEXT("Защитите союзную колонну!"), TEXT("Protégez le convoi allié !"), TEXT("Aizsargājiet sabiedroto kolonnu!"), TEXT("保护盟军车队！"), TEXT("¡Protege el convoy aliado!")}},
            {{TEXT("RETURN TO THE COMBAT AREA"), TEXT("ВЕРНИТЕСЬ НА ПОЛЕ БОЯ"), TEXT("RETOURNEZ DANS LA ZONE DE COMBAT"), TEXT("ATGRIEZIETIES KAUJAS ZONĀ"), TEXT("返回战斗区域"), TEXT("VUELVE A LA ZONA DE COMBATE")}},
            {{TEXT("RMB"), TEXT("ПКМ"), TEXT("RMB"), TEXT("RMB"), TEXT("鼠标右键"), TEXT("RMB")}},
            {{TEXT("Reload"), TEXT("Перезарядка"), TEXT("Recharger"), TEXT("Pārlādēt"), TEXT("装填弹药"), TEXT("Recargar")}},
            {{TEXT("Reload at any supply post"), TEXT("Перезаряжайтесь на любом пункте снабжения"), TEXT("Rechargez à n'importe quel poste de ravitaillement"), TEXT("Pārlādējiet jebkurā apgādes postenī"), TEXT("可在任意补给站装填弹药"), TEXT("Recarga en cualquier puesto de suministros")}},
            {{TEXT("Reset Section"), TEXT("Сбросить раздел"), TEXT("Réinitialiser la section"), TEXT("Atiestatīt sadaļu"), TEXT("重置此页"), TEXT("Restablecer sección")}},
            {{TEXT("Resolution"), TEXT("Разрешение"), TEXT("Résolution"), TEXT("Izšķirtspēja"), TEXT("分辨率"), TEXT("Resolución")}},
            {{TEXT("Restart"), TEXT("Начать заново"), TEXT("Recommencer"), TEXT("Sākt no jauna"), TEXT("重新开始"), TEXT("Reiniciar")}},
            {{TEXT("Resume"), TEXT("Продолжить"), TEXT("Reprendre"), TEXT("Turpināt"), TEXT("继续游戏"), TEXT("Continuar")}},
            {{TEXT("Return to  Post to Reload"), TEXT("Вернитесь на пост для перезарядки"), TEXT("Retournez à un poste pour recharger"), TEXT("Atgriezieties postenī, lai pārlādētu"), TEXT("返回补给站装填弹药"), TEXT("Vuelve a un puesto para recargar")}},
            {{TEXT("Revert"), TEXT("Отменить"), TEXT("Rétablir"), TEXT("Atjaunot"), TEXT("还原"), TEXT("Revertir")}},
            {{TEXT("SETTINGS"), TEXT("НАСТРОЙКИ"), TEXT("PARAMÈTRES"), TEXT("IESTATĪJUMI"), TEXT("设置"), TEXT("AJUSTES")}},
            {{TEXT("Scope Zoom"), TEXT("Увеличение прицела"), TEXT("Zoom de la lunette"), TEXT("Tēmēkļa tālummaiņa"), TEXT("瞄准镜缩放"), TEXT("Zoom de la mira")}},
            {{TEXT("Section reset. Click Apply to save."), TEXT("Раздел сброшен. Нажмите «Применить» для сохранения."), TEXT("Section réinitialisée. Cliquez sur Appliquer pour enregistrer."), TEXT("Sadaļa atiestatīta. Nospiediet Lietot, lai saglabātu."), TEXT("此页已重置。点击“应用”保存。"), TEXT("Sección restablecida. Pulsa Aplicar para guardar.")}},
            {{TEXT("Select"), TEXT("Выбрать"), TEXT("Choisir"), TEXT("Izvēlēties"), TEXT("选择"), TEXT("Seleccionar")}},
            {{TEXT("Settings"), TEXT("Настройки"), TEXT("Paramètres"), TEXT("Iestatījumi"), TEXT("设置"), TEXT("Ajustes")}},
            {{TEXT("TARGET DESTROYED"), TEXT("ЦЕЛЬ УНИЧТОЖЕНА"), TEXT("CIBLE DÉTRUITE"), TEXT("MĒRĶIS IZNĪCINĀTS"), TEXT("目标已摧毁"), TEXT("OBJETIVO DESTRUIDO")}},
            {{TEXT("Text Block"), TEXT("Текст"), TEXT("Texte"), TEXT("Teksts"), TEXT("文本"), TEXT("Texto")}},
            {{TEXT("This key is reserved or unsupported."), TEXT("Эта клавиша зарезервирована или не поддерживается."), TEXT("Cette touche est réservée ou non prise en charge."), TEXT("Šis taustiņš ir rezervēts vai netiek atbalstīts."), TEXT("此按键已保留或不受支持。"), TEXT("Esta tecla está reservada o no es compatible.")}},
            {{TEXT("Turn Left"), TEXT("Поворот налево"), TEXT("Tourner à gauche"), TEXT("Griezties pa kreisi"), TEXT("左转"), TEXT("Girar a la izquierda")}},
            {{TEXT("Turn Right"), TEXT("Поворот направо"), TEXT("Tourner à droite"), TEXT("Griezties pa labi"), TEXT("右转"), TEXT("Girar a la derecha")}},
            {{TEXT("Unlimited"), TEXT("Без ограничений"), TEXT("Illimitée"), TEXT("Neierobežots"), TEXT("不限"), TEXT("Sin límite")}},
            {{TEXT("Vertical Sync"), TEXT("Вертикальная синхронизация"), TEXT("Synchronisation verticale"), TEXT("Vertikālā sinhronizācija"), TEXT("垂直同步"), TEXT("Sincronización vertical")}},
            {{TEXT("Window Mode"), TEXT("Режим экрана"), TEXT("Mode d'affichage"), TEXT("Ekrāna režīms"), TEXT("窗口模式"), TEXT("Modo de pantalla")}},
            {{TEXT("Windowed"), TEXT("Оконный"), TEXT("Fenêtré"), TEXT("Loga režīms"), TEXT("窗口化"), TEXT("Ventana")}},
            {{TEXT("You betrayed your comrades"), TEXT("Вы предали своих товарищей"), TEXT("Vous avez trahi vos camarades"), TEXT("Jūs nodevāt savus biedrus"), TEXT("你背叛了战友"), TEXT("Has traicionado a tus compañeros")}},
            {{TEXT("You betrayed your homeland"), TEXT("Вы предали свою родину"), TEXT("Vous avez trahi votre patrie"), TEXT("Jūs nodevāt savu dzimteni"), TEXT("你背叛了祖国"), TEXT("Has traicionado a tu patria")}},
            {{TEXT("You failed to protect your allies."), TEXT("Вы не смогли защитить союзников."), TEXT("Vous n'avez pas réussi à protéger vos alliés."), TEXT("Jums neizdevās aizsargāt sabiedrotos."), TEXT("你未能保护盟军。"), TEXT("No has logrado proteger a tus aliados.")}},
            {{TEXT("You failed to protect yourself and your allies."), TEXT("Вы не смогли защитить себя и союзников."), TEXT("Vous n'avez pas réussi à vous protéger, ni vos alliés."), TEXT("Jums neizdevās aizsargāt sevi un sabiedrotos."), TEXT("你未能保护自己和盟军。"), TEXT("No has logrado protegerte ni proteger a tus aliados.")}},
            {{TEXT("You fled the battlefield! You are a deserter! Your actions cost your allies their lives!\nNo allied units survived the operation"), TEXT("Вы сбежали с поля боя! Вы — дезертир! Ваши действия стоили союзникам жизни!\nНи одно союзное подразделение не пережило операцию."), TEXT("Vous avez fui le champ de bataille ! Vous êtes un déserteur ! Vos actions ont coûté la vie à vos alliés !\nAucune unité alliée n'a survécu à l'opération."), TEXT("Jūs aizbēgāt no kaujas lauka! Jūs esat dezertieris! Jūsu rīcības dēļ sabiedrotie zaudēja dzīvību!\nNeviena sabiedroto vienība neizdzīvoja operācijā."), TEXT("你逃离了战场！你是逃兵！你的行为使盟军付出了生命的代价！\n本次行动中没有任何盟军单位生还。"), TEXT("¡Has huido del campo de batalla! ¡Eres un desertor! ¡Tus acciones les han costado la vida a tus aliados!\nNinguna unidad aliada sobrevivió a la operación.")}},
            {{TEXT("You survived and escorted the remaining allied units to safety"), TEXT("Вы выжили и сопроводили уцелевшие союзные подразделения в безопасное место"), TEXT("Vous avez survécu et escorté les unités alliées restantes en lieu sûr"), TEXT("Jūs izdzīvojāt un pavadījāt atlikušās sabiedroto vienības drošībā"), TEXT("你成功生还，并护送幸存的盟军部队抵达安全地点"), TEXT("Has sobrevivido y escoltado a las unidades aliadas restantes hasta un lugar seguro")}},
            {{TEXT("You survived and successfully protected all allied units"), TEXT("Вы выжили и успешно защитили все союзные подразделения"), TEXT("Vous avez survécu et protégé toutes les unités alliées"), TEXT("Jūs izdzīvojāt un veiksmīgi aizsargājāt visas sabiedroto vienības"), TEXT("你成功生还，并保护了所有盟军部队"), TEXT("Has sobrevivido y protegido a todas las unidades aliadas")}},
            {{TEXT("H — Toggle Controls Help\nLMB — Fire Main Gun\nSpace — Launch Missile\nR — Toggle Missile Reload\nF — Lock / Unlock Target (Scope View)"), TEXT("H — Показать / скрыть управление\nЛКМ — Огонь из основной пушки\nSpace — Пуск ракеты\nR — Включить / выключить перезарядку ракет\nF — Захватить / отпустить цель (вид через прицел)"), TEXT("H — Afficher / masquer l'aide\nLMB — Tirer au canon principal\nEspace — Lancer un missile\nR — Activer / arrêter le rechargement des missiles\nF — Verrouiller / libérer la cible (vue lunette)"), TEXT("H — Rādīt / paslēpt vadības palīdzību\nLMB — Šaut ar galveno lielgabalu\nSpace — Palaist raķeti\nR — Ieslēgt / izslēgt raķešu pārlādi\nF — Fiksēt / atlaist mērķi (tēmēkļa skatā)"), TEXT("H — 显示／隐藏操作帮助\n鼠标左键 — 主炮射击\n空格 — 发射导弹\nR — 开始／停止导弹装填\nF — 锁定／取消锁定目标（瞄准镜视角）"), TEXT("H — Mostrar / ocultar la ayuda\nLMB — Disparar el cañón principal\nEspacio — Lanzar misil\nR — Iniciar / detener la recarga de misiles\nF — Fijar / soltar objetivo (vista de la mira)")}},
            {{TEXT("Left Shift — Toggle Scope View\nHold C — Free Look (External View)\nZ — Toggle Zoom\nHold RMB — Zoom In (Scope View)"), TEXT("Left Shift — Переключить вид через прицел\nУдерживать C — Свободный обзор (внешний вид)\nZ — Переключить увеличение\nУдерживать ПКМ — Увеличить (вид через прицел)"), TEXT("Maj gauche — Basculer la vue lunette\nMaintenir C — Vue libre (vue externe)\nZ — Changer le zoom\nMaintenir RMB — Zoomer (vue lunette)"), TEXT("Kreisais Shift — Pārslēgt tēmēkļa skatu\nTurēt C — Brīvais skats (ārējais skats)\nZ — Pārslēgt tālummaiņu\nTurēt RMB — Tuvināt (tēmēkļa skatā)"), TEXT("左Shift — 切换瞄准镜视角\n按住C — 自由观察（外部视角）\nZ — 切换缩放\n按住鼠标右键 — 放大（瞄准镜视角）"), TEXT("Mayús izquierda — Alternar vista de la mira\nMantener C — Vista libre (vista exterior)\nZ — Cambiar el zoom\nMantener RMB — Acercar (vista de la mira)")}},
            {{TEXT("W — Move Forward\nS — Brake / Reverse\nA / D — Steer Left / Right\nMouse — Aim / Look Around"), TEXT("W — Движение вперёд\nS — Торможение / задний ход\nA / D — Поворот налево / направо\nМышь — Прицеливание / обзор"), TEXT("W — Avancer\nS — Freiner / reculer\nA / D — Tourner à gauche / droite\nSouris — Viser / regarder autour de soi"), TEXT("W — Braukt uz priekšu\nS — Bremzēt / braukt atpakaļ\nA / D — Griezties pa kreisi / pa labi\nPele — Tēmēt / skatīties apkārt"), TEXT("W — 前进\nS — 刹车／后退\nA / D — 左转／右转\n鼠标 — 瞄准／观察"), TEXT("W — Avanzar\nS — Frenar / retroceder\nA / D — Girar a la izquierda / derecha\nRatón — Apuntar / mirar alrededor")}},
            {{TEXT("Scope zoom"), TEXT("Приближение прицела"), TEXT("Zoom de la lunette"), TEXT("Tēmēkļa tālummaiņa"), TEXT("瞄准镜缩放"), TEXT("Zoom de la mira")}},
            {{TEXT("Fire cannon"), TEXT("Огонь из пушки"), TEXT("Tirer au canon"), TEXT("Šaut ar lielgabalu"), TEXT("机炮射击"), TEXT("Disparar cañón")}},
            {{TEXT("Launch missile"), TEXT("Пуск ракеты"), TEXT("Lancer un missile"), TEXT("Palaist raķeti"), TEXT("发射导弹"), TEXT("Lanzar misil")}},
            {{TEXT("Move forward"), TEXT("Движение вперёд"), TEXT("Avancer"), TEXT("Braukt uz priekšu"), TEXT("前进"), TEXT("Avanzar")}},
            {{TEXT("Turn left"), TEXT("Поворот налево"), TEXT("Tourner à gauche"), TEXT("Pagriezties pa kreisi"), TEXT("左转"), TEXT("Girar a la izquierda")}},
            {{TEXT("Turn right"), TEXT("Поворот направо"), TEXT("Tourner à droite"), TEXT("Pagriezties pa labi"), TEXT("右转"), TEXT("Girar a la derecha")}},
            {{TEXT("Switch camera / Zoom in"), TEXT("Смена камеры / Приближение"), TEXT("Changer de caméra / Zoomer"), TEXT("Mainīt kameru / Tuvināt"), TEXT("切换视角 / 放大"), TEXT("Cambiar cámara / Acercar")}},
            {{TEXT("Free look"), TEXT("Свободный обзор"), TEXT("Vue libre"), TEXT("Brīvais skats"), TEXT("自由观察"), TEXT("Vista libre")}},
            {{TEXT("Lock target"), TEXT("Захват цели"), TEXT("Verrouiller la cible"), TEXT("Fiksēt mērķi"), TEXT("锁定目标"), TEXT("Fijar objetivo")}},
        };
        return Rows;
    }

    const FManualGameText* FindManualGameText(const FString& Value)
    {
        // Keep headings such as SETTINGS distinct from button labels such as Settings.
        for (const auto& Row : ManualGameTexts())
            if (Row.Values[0].Equals(Value, ESearchCase::CaseSensitive)) return &Row;
        // Recognize the previous translation when Apply refreshes an open screen.
        for (const auto& Row : ManualGameTexts())
            for (const FString& Text : Row.Values)
                if (Text.Equals(Value, ESearchCase::CaseSensitive)) return &Row;
        return nullptr;
    }
}


// Translate explicit game strings without changing Unreal's global culture.
FText UGameTranslationsFunctionLibrary::TranslateText(FText Source)
{
    const FString Value = Source.ToString().Replace(TEXT("\r"), TEXT(""));
    const FManualGameText* Entry = FindManualGameText(Value);
    if (!Entry) return Source;
    return FText::FromString(Entry->Values[FMath::Clamp(LanguageNum - 1, 0, 5)]);
}


FText UGameTranslationsFunctionLibrary::TranslateString(const FString& Source)
{
    return TranslateText(FText::FromString(Source));
}


FName UGameTranslationsFunctionLibrary::GetLanguage()
{
    return LanguageCodes()[FMath::Clamp(LanguageNum - 1, 0, 5)];
}


const TArray<FName>& UGameTranslationsFunctionLibrary::LanguageCodes()
{
    static const TArray<FName> Codes = {TEXT("EN"), TEXT("RU"), TEXT("FR"), TEXT("LV"), TEXT("ZH"), TEXT("ES")};
    return Codes;
}


const TArray<FString>& UGameTranslationsFunctionLibrary::LanguageNames()
{
    static const TArray<FString> Names = {TEXT("English"), TEXT("Русский"), TEXT("Français"), TEXT("Latviešu"), TEXT("简体中文"), TEXT("Español")};
    return Names;
}


void UGameTranslationsFunctionLibrary::ApplyWidgetTranslations(UUserWidget* Widget)
{
    if (!IsValid(Widget) || !Widget->WidgetTree) return;
    Widget->WidgetTree->ForEachWidget([](UWidget* Child)
    {
        if (auto* Label = Cast<UTextBlock>(Child))
        {
            // SetText clears bindings; bound values are translated in their Blueprint getter.
            if (!Label->TextDelegate.IsBound())
            {
                const FText Current = Label->GetText();
                const FText Translated = TranslateText(Current);
                if (Current.ToString() != Translated.ToString()) Label->SetText(Translated);
            }
        }
        if (auto* Selector = Cast<UInputKeySelector>(Child))
        {
            Selector->SetKeySelectionText(TranslateString(TEXT("Press a key...")));
            Selector->SetNoKeySpecifiedText(TranslateString(TEXT("Select")));
        }
        if (auto* Screen = Cast<UUserWidget>(Child)) ApplyWidgetTranslations(Screen);
    });
}


void UGameTranslationsFunctionLibrary::RefreshOpenWidgets(UObject* WorldContextObject)
{
    UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull) : nullptr;
    if (!World) return;
    for (TObjectIterator<UUserWidget> It; It; ++It)
    {
        if (!It->IsTemplate() && It->GetWorld() == World) ApplyWidgetTranslations(*It);
    }
}
