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
	constexpr int32 GameTextCount = 97;

	// Game text translations
	FText ManualGameText(int32 TextIndex, int32 LanguageNum)
	{
		FText Text;

		switch (LanguageNum)
		{
		case 2: // RU
			switch (TextIndex)
			{
			case 0: // APEX BARRAGE
				Text = FText::FromString(TEXT("APEX BARRAGE"));
				break;

			case 1: // Aim
				Text = FText::FromString(TEXT("Прицеливание"));
				break;

			case 2: // Apply
				Text = FText::FromString(TEXT("Применить"));
				break;

			case 3: // Audio
				Text = FText::FromString(TEXT("Звук"));
				break;

			case 4: // Back
				Text = FText::FromString(TEXT("Назад"));
				break;

			case 5: // Borderless (Desktop Resolution)
				Text = FText::FromString(TEXT("Без рамки (разрешение рабочего стола)"));
				break;

			case 6: // Brake
				Text = FText::FromString(TEXT("Тормоз"));
				break;

			case 7: // CONTROLS:
				Text = FText::FromString(TEXT("УПРАВЛЕНИЕ:"));
				break;

			case 8: // Click Apply to save volume settings.
				Text = FText::FromString(TEXT("Нажмите «Применить», чтобы сохранить громкость."));
				break;

			case 9: // Click Apply to save your bindings.
				Text = FText::FromString(TEXT("Нажмите «Применить», чтобы сохранить назначение клавиш."));
				break;

			case 10: // Click Apply to save your changes.
				Text = FText::FromString(TEXT("Нажмите «Применить», чтобы сохранить изменения."));
				break;

			case 11: // Click Apply to save your language.
				Text = FText::FromString(TEXT("Нажмите «Применить», чтобы сохранить язык."));
				break;

			case 12: // Click a binding, then press a key. Esc cancels. Defaults are on the right.
				Text = FText::FromString(TEXT("Выберите действие и нажмите клавишу. Esc — отмена. Справа указаны исходные клавиши."));
				break;

			case 13: // Confirm display changes within 15 seconds.
				Text = FText::FromString(TEXT("Подтвердите настройки экрана в течение 15 секунд."));
				break;

			case 14: // Controls
				Text = FText::FromString(TEXT("Управление"));
				break;

			case 15: // Controls Help
				Text = FText::FromString(TEXT("Подсказки управления"));
				break;

			case 16: // Could not open the main menu.
				Text = FText::FromString(TEXT("Не удалось открыть главное меню."));
				break;

			case 17: // Could not save settings.
				Text = FText::FromString(TEXT("Не удалось сохранить настройки."));
				break;

			case 18: // Current: {0}
				Text = FText::FromString(TEXT("Текущее: {0}"));
				break;

			case 19: // Display
				Text = FText::FromString(TEXT("Экран"));
				break;

			case 20: // Effects Volume
				Text = FText::FromString(TEXT("Громкость эффектов"));
				break;

			case 21: // Exit
				Text = FText::FromString(TEXT("Выход"));
				break;

			case 22: // FULL VICTORY
				Text = FText::FromString(TEXT("ПОЛНАЯ ПОБЕДА"));
				break;

			case 23: // Fire Cannon
				Text = FText::FromString(TEXT("Огонь из пушки"));
				break;

			case 24: // Frame Rate Limit
				Text = FText::FromString(TEXT("Ограничение частоты кадров"));
				break;

			case 25: // Free Look
				Text = FText::FromString(TEXT("Свободный обзор"));
				break;

			case 26: // Fullscreen
				Text = FText::FromString(TEXT("Полный экран"));
				break;

			case 27: // Graphics Quality
				Text = FText::FromString(TEXT("Качество графики"));
				break;

			case 28: // High
				Text = FText::FromString(TEXT("Высокое"));
				break;

			case 29: // Keep
				Text = FText::FromString(TEXT("Сохранить"));
				break;

			case 30: // Keep these display settings?
				Text = FText::FromString(TEXT("Сохранить эти настройки экрана?"));
				break;

			case 31: // Keep these display settings? Reverting in {0} seconds.
				Text = FText::FromString(TEXT("Сохранить эти настройки экрана? Возврат через {0} сек."));
				break;

			case 32: // Key {0} is already in use.
				Text = FText::FromString(TEXT("Клавиша {0} уже используется."));
				break;

			case 33: // LMB
				Text = FText::FromString(TEXT("ЛКМ"));
				break;

			case 34: // Language
				Text = FText::FromString(TEXT("Язык"));
				break;

			case 35: // Launch Missile
				Text = FText::FromString(TEXT("Пуск ракеты"));
				break;

			case 36: // Loading...
				Text = FText::FromString(TEXT("Загрузка…"));
				break;

			case 37: // Lock Target
				Text = FText::FromString(TEXT("Захват цели"));
				break;

			case 38: // Low
				Text = FText::FromString(TEXT("Низкое"));
				break;

			case 39: // MISSION FAILED
				Text = FText::FromString(TEXT("МИССИЯ ПРОВАЛЕНА"));
				break;

			case 40: // MMB
				Text = FText::FromString(TEXT("СКМ"));
				break;

			case 41: // Main Menu
				Text = FText::FromString(TEXT("Главное меню"));
				break;

			case 42: // Main menu class is not assigned.
				Text = FText::FromString(TEXT("Не назначен класс главного меню."));
				break;

			case 43: // Master Volume
				Text = FText::FromString(TEXT("Общая громкость"));
				break;

			case 44: // Medium
				Text = FText::FromString(TEXT("Среднее"));
				break;

			case 45: // Move Backward
				Text = FText::FromString(TEXT("Движение назад"));
				break;

			case 46: // Move Forward
				Text = FText::FromString(TEXT("Движение вперёд"));
				break;

			case 47: // Music Volume
				Text = FText::FromString(TEXT("Громкость музыки"));
				break;

			case 48: // PARTIAL VICTORY
				Text = FText::FromString(TEXT("ЧАСТИЧНАЯ ПОБЕДА"));
				break;

			case 49: // Pause
				Text = FText::FromString(TEXT("Пауза"));
				break;

			case 50: // Play
				Text = FText::FromString(TEXT("Играть"));
				break;

			case 51: // Please wait
				Text = FText::FromString(TEXT("Пожалуйста, подождите"));
				break;

			case 52: // Press a key...
				Text = FText::FromString(TEXT("Нажмите клавишу…"));
				break;

			case 53: // Previous display settings restored.
				Text = FText::FromString(TEXT("Прежние настройки экрана восстановлены."));
				break;

			case 54: // Protect the allied convoy!
				Text = FText::FromString(TEXT("Защитите союзную колонну!"));
				break;

			case 55: // RETURN TO THE COMBAT AREA
				Text = FText::FromString(TEXT("ВЕРНИТЕСЬ НА ПОЛЕ БОЯ"));
				break;

			case 56: // RMB
				Text = FText::FromString(TEXT("ПКМ"));
				break;

			case 57: // Reload
				Text = FText::FromString(TEXT("Перезарядка"));
				break;

			case 58: // Reload at any supply post
				Text = FText::FromString(TEXT("Перезаряжайтесь на любом пункте снабжения"));
				break;

			case 59: // Reset Section
				Text = FText::FromString(TEXT("Сбросить раздел"));
				break;

			case 60: // Resolution
				Text = FText::FromString(TEXT("Разрешение"));
				break;

			case 61: // Restart
				Text = FText::FromString(TEXT("Начать заново"));
				break;

			case 62: // Resume
				Text = FText::FromString(TEXT("Продолжить"));
				break;

			case 63: // Return to  Post to Reload
				Text = FText::FromString(TEXT("Вернитесь на пост для перезарядки"));
				break;

			case 64: // Revert
				Text = FText::FromString(TEXT("Отменить"));
				break;

			case 65: // SETTINGS
				Text = FText::FromString(TEXT("НАСТРОЙКИ"));
				break;

			case 66: // Scope Zoom
				Text = FText::FromString(TEXT("Увеличение прицела"));
				break;

			case 67: // Section reset. Click Apply to save.
				Text = FText::FromString(TEXT("Раздел сброшен. Нажмите «Применить» для сохранения."));
				break;

			case 68: // Select
				Text = FText::FromString(TEXT("Выбрать"));
				break;

			case 69: // Settings
				Text = FText::FromString(TEXT("Настройки"));
				break;

			case 70: // TARGET DESTROYED
				Text = FText::FromString(TEXT("ЦЕЛЬ УНИЧТОЖЕНА"));
				break;

			case 71: // This key is reserved or unsupported.
				Text = FText::FromString(TEXT("Эта клавиша зарезервирована или не поддерживается."));
				break;

			case 72: // Turn Left
				Text = FText::FromString(TEXT("Поворот налево"));
				break;

			case 73: // Turn Right
				Text = FText::FromString(TEXT("Поворот направо"));
				break;

			case 74: // Unlimited
				Text = FText::FromString(TEXT("Без ограничений"));
				break;

			case 75: // Vertical Sync
				Text = FText::FromString(TEXT("Вертикальная синхронизация"));
				break;

			case 76: // Window Mode
				Text = FText::FromString(TEXT("Режим экрана"));
				break;

			case 77: // Windowed
				Text = FText::FromString(TEXT("Оконный"));
				break;

			case 78: // You betrayed your comrades
				Text = FText::FromString(TEXT("Вы предали своих товарищей"));
				break;

			case 79: // You betrayed your homeland
				Text = FText::FromString(TEXT("Вы предали свою родину"));
				break;

			case 80: // You failed to protect your allies.
				Text = FText::FromString(TEXT("Вы не смогли защитить союзников."));
				break;

			case 81: // You failed to protect yourself and your allies.
				Text = FText::FromString(TEXT("Вы не смогли защитить себя и союзников."));
				break;

			case 82: // You fled the battlefield! You are a deserter! Your actions cost your allies their lives!
				Text = FText::FromString(TEXT("Вы сбежали с поля боя! Вы — дезертир! Ваши действия стоили союзникам жизни!\nНи одно союзное подразделение не пережило операцию."));
				break;

			case 83: // You survived and escorted the remaining allied units to safety
				Text = FText::FromString(TEXT("Вы выжили и сопроводили уцелевшие союзные подразделения в безопасное место"));
				break;

			case 84: // You survived and successfully protected all allied units
				Text = FText::FromString(TEXT("Вы выжили и успешно защитили все союзные подразделения"));
				break;

			case 85: // H — Toggle Controls Help
				Text = FText::FromString(TEXT("H — Показать / скрыть управление\nЛКМ — Огонь из основной пушки\nSpace — Пуск ракеты\nR — Включить / выключить перезарядку ракет\nF — Захватить / отпустить цель (вид через прицел)"));
				break;

			case 86: // Left Shift — Toggle Scope View
				Text = FText::FromString(TEXT("Left Shift — Переключить вид через прицел\nУдерживать C — Свободный обзор (внешний вид)\nZ — Переключить увеличение\nУдерживать ПКМ — Увеличить (вид через прицел)"));
				break;

			case 87: // W — Move Forward
				Text = FText::FromString(TEXT("W — Движение вперёд\nS — Торможение / задний ход\nA / D — Поворот налево / направо\nМышь — Прицеливание / обзор"));
				break;

			case 88: // Scope zoom
				Text = FText::FromString(TEXT("Приближение прицела"));
				break;

			case 89: // Fire cannon
				Text = FText::FromString(TEXT("Огонь из пушки"));
				break;

			case 90: // Launch missile
				Text = FText::FromString(TEXT("Пуск ракеты"));
				break;

			case 91: // Move forward
				Text = FText::FromString(TEXT("Движение вперёд"));
				break;

			case 92: // Turn left
				Text = FText::FromString(TEXT("Поворот налево"));
				break;

			case 93: // Turn right
				Text = FText::FromString(TEXT("Поворот направо"));
				break;

			case 94: // Switch camera / Zoom in
				Text = FText::FromString(TEXT("Смена камеры / Приближение"));
				break;

			case 95: // Free look
				Text = FText::FromString(TEXT("Свободный обзор"));
				break;

			case 96: // Lock target
				Text = FText::FromString(TEXT("Захват цели"));
				break;

			}
			break;

		case 3: // FR
			switch (TextIndex)
			{
			case 0: // APEX BARRAGE
				Text = FText::FromString(TEXT("APEX BARRAGE"));
				break;

			case 1: // Aim
				Text = FText::FromString(TEXT("Viser"));
				break;

			case 2: // Apply
				Text = FText::FromString(TEXT("Appliquer"));
				break;

			case 3: // Audio
				Text = FText::FromString(TEXT("Audio"));
				break;

			case 4: // Back
				Text = FText::FromString(TEXT("Retour"));
				break;

			case 5: // Borderless (Desktop Resolution)
				Text = FText::FromString(TEXT("Sans bordure (résolution du bureau)"));
				break;

			case 6: // Brake
				Text = FText::FromString(TEXT("Freiner"));
				break;

			case 7: // CONTROLS:
				Text = FText::FromString(TEXT("COMMANDES :"));
				break;

			case 8: // Click Apply to save volume settings.
				Text = FText::FromString(TEXT("Cliquez sur Appliquer pour enregistrer le volume."));
				break;

			case 9: // Click Apply to save your bindings.
				Text = FText::FromString(TEXT("Cliquez sur Appliquer pour enregistrer les touches."));
				break;

			case 10: // Click Apply to save your changes.
				Text = FText::FromString(TEXT("Cliquez sur Appliquer pour enregistrer les modifications."));
				break;

			case 11: // Click Apply to save your language.
				Text = FText::FromString(TEXT("Cliquez sur Appliquer pour enregistrer la langue."));
				break;

			case 12: // Click a binding, then press a key. Esc cancels. Defaults are on the right.
				Text = FText::FromString(TEXT("Cliquez sur une commande, puis appuyez sur une touche. Échap annule. Les touches par défaut sont à droite."));
				break;

			case 13: // Confirm display changes within 15 seconds.
				Text = FText::FromString(TEXT("Confirmez l'affichage dans les 15 secondes."));
				break;

			case 14: // Controls
				Text = FText::FromString(TEXT("Commandes"));
				break;

			case 15: // Controls Help
				Text = FText::FromString(TEXT("Aide aux commandes"));
				break;

			case 16: // Could not open the main menu.
				Text = FText::FromString(TEXT("Impossible d'ouvrir le menu principal."));
				break;

			case 17: // Could not save settings.
				Text = FText::FromString(TEXT("Impossible d'enregistrer les paramètres."));
				break;

			case 18: // Current: {0}
				Text = FText::FromString(TEXT("Actuel : {0}"));
				break;

			case 19: // Display
				Text = FText::FromString(TEXT("Affichage"));
				break;

			case 20: // Effects Volume
				Text = FText::FromString(TEXT("Volume des effets"));
				break;

			case 21: // Exit
				Text = FText::FromString(TEXT("Quitter"));
				break;

			case 22: // FULL VICTORY
				Text = FText::FromString(TEXT("VICTOIRE TOTALE"));
				break;

			case 23: // Fire Cannon
				Text = FText::FromString(TEXT("Tirer au canon"));
				break;

			case 24: // Frame Rate Limit
				Text = FText::FromString(TEXT("Limite d'images par seconde"));
				break;

			case 25: // Free Look
				Text = FText::FromString(TEXT("Vue libre"));
				break;

			case 26: // Fullscreen
				Text = FText::FromString(TEXT("Plein écran"));
				break;

			case 27: // Graphics Quality
				Text = FText::FromString(TEXT("Qualité graphique"));
				break;

			case 28: // High
				Text = FText::FromString(TEXT("Élevée"));
				break;

			case 29: // Keep
				Text = FText::FromString(TEXT("Conserver"));
				break;

			case 30: // Keep these display settings?
				Text = FText::FromString(TEXT("Conserver ces paramètres d'affichage ?"));
				break;

			case 31: // Keep these display settings? Reverting in {0} seconds.
				Text = FText::FromString(TEXT("Conserver cet affichage ? Rétablissement dans {0} secondes."));
				break;

			case 32: // Key {0} is already in use.
				Text = FText::FromString(TEXT("La touche {0} est déjà utilisée."));
				break;

			case 33: // LMB
				Text = FText::FromString(TEXT("LMB"));
				break;

			case 34: // Language
				Text = FText::FromString(TEXT("Langue"));
				break;

			case 35: // Launch Missile
				Text = FText::FromString(TEXT("Lancer un missile"));
				break;

			case 36: // Loading...
				Text = FText::FromString(TEXT("Chargement…"));
				break;

			case 37: // Lock Target
				Text = FText::FromString(TEXT("Verrouiller la cible"));
				break;

			case 38: // Low
				Text = FText::FromString(TEXT("Faible"));
				break;

			case 39: // MISSION FAILED
				Text = FText::FromString(TEXT("ÉCHEC DE LA MISSION"));
				break;

			case 40: // MMB
				Text = FText::FromString(TEXT("MMB"));
				break;

			case 41: // Main Menu
				Text = FText::FromString(TEXT("Menu principal"));
				break;

			case 42: // Main menu class is not assigned.
				Text = FText::FromString(TEXT("La classe du menu principal n'est pas définie."));
				break;

			case 43: // Master Volume
				Text = FText::FromString(TEXT("Volume général"));
				break;

			case 44: // Medium
				Text = FText::FromString(TEXT("Moyenne"));
				break;

			case 45: // Move Backward
				Text = FText::FromString(TEXT("Reculer"));
				break;

			case 46: // Move Forward
				Text = FText::FromString(TEXT("Avancer"));
				break;

			case 47: // Music Volume
				Text = FText::FromString(TEXT("Volume de la musique"));
				break;

			case 48: // PARTIAL VICTORY
				Text = FText::FromString(TEXT("VICTOIRE PARTIELLE"));
				break;

			case 49: // Pause
				Text = FText::FromString(TEXT("Pause"));
				break;

			case 50: // Play
				Text = FText::FromString(TEXT("Jouer"));
				break;

			case 51: // Please wait
				Text = FText::FromString(TEXT("Veuillez patienter"));
				break;

			case 52: // Press a key...
				Text = FText::FromString(TEXT("Appuyez sur une touche…"));
				break;

			case 53: // Previous display settings restored.
				Text = FText::FromString(TEXT("Les paramètres d'affichage précédents ont été rétablis."));
				break;

			case 54: // Protect the allied convoy!
				Text = FText::FromString(TEXT("Protégez le convoi allié !"));
				break;

			case 55: // RETURN TO THE COMBAT AREA
				Text = FText::FromString(TEXT("RETOURNEZ DANS LA ZONE DE COMBAT"));
				break;

			case 56: // RMB
				Text = FText::FromString(TEXT("RMB"));
				break;

			case 57: // Reload
				Text = FText::FromString(TEXT("Recharger"));
				break;

			case 58: // Reload at any supply post
				Text = FText::FromString(TEXT("Rechargez à n'importe quel poste de ravitaillement"));
				break;

			case 59: // Reset Section
				Text = FText::FromString(TEXT("Réinitialiser la section"));
				break;

			case 60: // Resolution
				Text = FText::FromString(TEXT("Résolution"));
				break;

			case 61: // Restart
				Text = FText::FromString(TEXT("Recommencer"));
				break;

			case 62: // Resume
				Text = FText::FromString(TEXT("Reprendre"));
				break;

			case 63: // Return to  Post to Reload
				Text = FText::FromString(TEXT("Retournez à un poste pour recharger"));
				break;

			case 64: // Revert
				Text = FText::FromString(TEXT("Rétablir"));
				break;

			case 65: // SETTINGS
				Text = FText::FromString(TEXT("PARAMÈTRES"));
				break;

			case 66: // Scope Zoom
				Text = FText::FromString(TEXT("Zoom de la lunette"));
				break;

			case 67: // Section reset. Click Apply to save.
				Text = FText::FromString(TEXT("Section réinitialisée. Cliquez sur Appliquer pour enregistrer."));
				break;

			case 68: // Select
				Text = FText::FromString(TEXT("Choisir"));
				break;

			case 69: // Settings
				Text = FText::FromString(TEXT("Paramètres"));
				break;

			case 70: // TARGET DESTROYED
				Text = FText::FromString(TEXT("CIBLE DÉTRUITE"));
				break;

			case 71: // This key is reserved or unsupported.
				Text = FText::FromString(TEXT("Cette touche est réservée ou non prise en charge."));
				break;

			case 72: // Turn Left
				Text = FText::FromString(TEXT("Tourner à gauche"));
				break;

			case 73: // Turn Right
				Text = FText::FromString(TEXT("Tourner à droite"));
				break;

			case 74: // Unlimited
				Text = FText::FromString(TEXT("Illimitée"));
				break;

			case 75: // Vertical Sync
				Text = FText::FromString(TEXT("Synchronisation verticale"));
				break;

			case 76: // Window Mode
				Text = FText::FromString(TEXT("Mode d'affichage"));
				break;

			case 77: // Windowed
				Text = FText::FromString(TEXT("Fenêtré"));
				break;

			case 78: // You betrayed your comrades
				Text = FText::FromString(TEXT("Vous avez trahi vos camarades"));
				break;

			case 79: // You betrayed your homeland
				Text = FText::FromString(TEXT("Vous avez trahi votre patrie"));
				break;

			case 80: // You failed to protect your allies.
				Text = FText::FromString(TEXT("Vous n'avez pas réussi à protéger vos alliés."));
				break;

			case 81: // You failed to protect yourself and your allies.
				Text = FText::FromString(TEXT("Vous n'avez pas réussi à vous protéger, ni vos alliés."));
				break;

			case 82: // You fled the battlefield! You are a deserter! Your actions cost your allies their lives!
				Text = FText::FromString(TEXT("Vous avez fui le champ de bataille ! Vous êtes un déserteur ! Vos actions ont coûté la vie à vos alliés !\nAucune unité alliée n'a survécu à l'opération."));
				break;

			case 83: // You survived and escorted the remaining allied units to safety
				Text = FText::FromString(TEXT("Vous avez survécu et escorté les unités alliées restantes en lieu sûr"));
				break;

			case 84: // You survived and successfully protected all allied units
				Text = FText::FromString(TEXT("Vous avez survécu et protégé toutes les unités alliées"));
				break;

			case 85: // H — Toggle Controls Help
				Text = FText::FromString(TEXT("H — Afficher / masquer l'aide\nLMB — Tirer au canon principal\nEspace — Lancer un missile\nR — Activer / arrêter le rechargement des missiles\nF — Verrouiller / libérer la cible (vue lunette)"));
				break;

			case 86: // Left Shift — Toggle Scope View
				Text = FText::FromString(TEXT("Maj gauche — Basculer la vue lunette\nMaintenir C — Vue libre (vue externe)\nZ — Changer le zoom\nMaintenir RMB — Zoomer (vue lunette)"));
				break;

			case 87: // W — Move Forward
				Text = FText::FromString(TEXT("W — Avancer\nS — Freiner / reculer\nA / D — Tourner à gauche / droite\nSouris — Viser / regarder autour de soi"));
				break;

			case 88: // Scope zoom
				Text = FText::FromString(TEXT("Zoom de la lunette"));
				break;

			case 89: // Fire cannon
				Text = FText::FromString(TEXT("Tirer au canon"));
				break;

			case 90: // Launch missile
				Text = FText::FromString(TEXT("Lancer un missile"));
				break;

			case 91: // Move forward
				Text = FText::FromString(TEXT("Avancer"));
				break;

			case 92: // Turn left
				Text = FText::FromString(TEXT("Tourner à gauche"));
				break;

			case 93: // Turn right
				Text = FText::FromString(TEXT("Tourner à droite"));
				break;

			case 94: // Switch camera / Zoom in
				Text = FText::FromString(TEXT("Changer de caméra / Zoomer"));
				break;

			case 95: // Free look
				Text = FText::FromString(TEXT("Vue libre"));
				break;

			case 96: // Lock target
				Text = FText::FromString(TEXT("Verrouiller la cible"));
				break;

			}
			break;

		case 4: // LV
			switch (TextIndex)
			{
			case 0: // APEX BARRAGE
				Text = FText::FromString(TEXT("APEX BARRAGE"));
				break;

			case 1: // Aim
				Text = FText::FromString(TEXT("Tēmēt"));
				break;

			case 2: // Apply
				Text = FText::FromString(TEXT("Lietot"));
				break;

			case 3: // Audio
				Text = FText::FromString(TEXT("Skaņa"));
				break;

			case 4: // Back
				Text = FText::FromString(TEXT("Atpakaļ"));
				break;

			case 5: // Borderless (Desktop Resolution)
				Text = FText::FromString(TEXT("Bez apmalēm (darbvirsmas izšķirtspēja)"));
				break;

			case 6: // Brake
				Text = FText::FromString(TEXT("Bremzēt"));
				break;

			case 7: // CONTROLS:
				Text = FText::FromString(TEXT("VADĪBA:"));
				break;

			case 8: // Click Apply to save volume settings.
				Text = FText::FromString(TEXT("Nospiediet Lietot, lai saglabātu skaļuma iestatījumus."));
				break;

			case 9: // Click Apply to save your bindings.
				Text = FText::FromString(TEXT("Nospiediet Lietot, lai saglabātu taustiņu piesaistes."));
				break;

			case 10: // Click Apply to save your changes.
				Text = FText::FromString(TEXT("Nospiediet Lietot, lai saglabātu izmaiņas."));
				break;

			case 11: // Click Apply to save your language.
				Text = FText::FromString(TEXT("Nospiediet Lietot, lai saglabātu valodu."));
				break;

			case 12: // Click a binding, then press a key. Esc cancels. Defaults are on the right.
				Text = FText::FromString(TEXT("Izvēlieties piesaisti un nospiediet taustiņu. Esc atceļ. Noklusējuma taustiņi redzami labajā pusē."));
				break;

			case 13: // Confirm display changes within 15 seconds.
				Text = FText::FromString(TEXT("Apstipriniet ekrāna izmaiņas 15 sekunžu laikā."));
				break;

			case 14: // Controls
				Text = FText::FromString(TEXT("Vadība"));
				break;

			case 15: // Controls Help
				Text = FText::FromString(TEXT("Vadības palīdzība"));
				break;

			case 16: // Could not open the main menu.
				Text = FText::FromString(TEXT("Neizdevās atvērt galveno izvēlni."));
				break;

			case 17: // Could not save settings.
				Text = FText::FromString(TEXT("Neizdevās saglabāt iestatījumus."));
				break;

			case 18: // Current: {0}
				Text = FText::FromString(TEXT("Pašreizējais: {0}"));
				break;

			case 19: // Display
				Text = FText::FromString(TEXT("Ekrāns"));
				break;

			case 20: // Effects Volume
				Text = FText::FromString(TEXT("Efektu skaļums"));
				break;

			case 21: // Exit
				Text = FText::FromString(TEXT("Iziet"));
				break;

			case 22: // FULL VICTORY
				Text = FText::FromString(TEXT("PILNĪGA UZVARA"));
				break;

			case 23: // Fire Cannon
				Text = FText::FromString(TEXT("Šaut ar lielgabalu"));
				break;

			case 24: // Frame Rate Limit
				Text = FText::FromString(TEXT("Kadru ātruma ierobežojums"));
				break;

			case 25: // Free Look
				Text = FText::FromString(TEXT("Brīvais skats"));
				break;

			case 26: // Fullscreen
				Text = FText::FromString(TEXT("Pilnekrāna režīms"));
				break;

			case 27: // Graphics Quality
				Text = FText::FromString(TEXT("Grafikas kvalitāte"));
				break;

			case 28: // High
				Text = FText::FromString(TEXT("Augsta"));
				break;

			case 29: // Keep
				Text = FText::FromString(TEXT("Saglabāt"));
				break;

			case 30: // Keep these display settings?
				Text = FText::FromString(TEXT("Vai saglabāt šos ekrāna iestatījumus?"));
				break;

			case 31: // Keep these display settings? Reverting in {0} seconds.
				Text = FText::FromString(TEXT("Vai saglabāt šos iestatījumus? Atjaunošana pēc {0} sek."));
				break;

			case 32: // Key {0} is already in use.
				Text = FText::FromString(TEXT("Taustiņš {0} jau tiek izmantots."));
				break;

			case 33: // LMB
				Text = FText::FromString(TEXT("LMB"));
				break;

			case 34: // Language
				Text = FText::FromString(TEXT("Valoda"));
				break;

			case 35: // Launch Missile
				Text = FText::FromString(TEXT("Palaist raķeti"));
				break;

			case 36: // Loading...
				Text = FText::FromString(TEXT("Ielāde…"));
				break;

			case 37: // Lock Target
				Text = FText::FromString(TEXT("Fiksēt mērķi"));
				break;

			case 38: // Low
				Text = FText::FromString(TEXT("Zema"));
				break;

			case 39: // MISSION FAILED
				Text = FText::FromString(TEXT("MISIJA NEIZDEVĀS"));
				break;

			case 40: // MMB
				Text = FText::FromString(TEXT("MMB"));
				break;

			case 41: // Main Menu
				Text = FText::FromString(TEXT("Galvenā izvēlne"));
				break;

			case 42: // Main menu class is not assigned.
				Text = FText::FromString(TEXT("Nav norādīta galvenās izvēlnes klase."));
				break;

			case 43: // Master Volume
				Text = FText::FromString(TEXT("Kopējais skaļums"));
				break;

			case 44: // Medium
				Text = FText::FromString(TEXT("Vidēja"));
				break;

			case 45: // Move Backward
				Text = FText::FromString(TEXT("Braukt atpakaļ"));
				break;

			case 46: // Move Forward
				Text = FText::FromString(TEXT("Braukt uz priekšu"));
				break;

			case 47: // Music Volume
				Text = FText::FromString(TEXT("Mūzikas skaļums"));
				break;

			case 48: // PARTIAL VICTORY
				Text = FText::FromString(TEXT("DAĻĒJA UZVARA"));
				break;

			case 49: // Pause
				Text = FText::FromString(TEXT("Pauze"));
				break;

			case 50: // Play
				Text = FText::FromString(TEXT("Spēlēt"));
				break;

			case 51: // Please wait
				Text = FText::FromString(TEXT("Lūdzu, uzgaidiet"));
				break;

			case 52: // Press a key...
				Text = FText::FromString(TEXT("Nospiediet taustiņu…"));
				break;

			case 53: // Previous display settings restored.
				Text = FText::FromString(TEXT("Iepriekšējie ekrāna iestatījumi ir atjaunoti."));
				break;

			case 54: // Protect the allied convoy!
				Text = FText::FromString(TEXT("Aizsargājiet sabiedroto kolonnu!"));
				break;

			case 55: // RETURN TO THE COMBAT AREA
				Text = FText::FromString(TEXT("ATGRIEZIETIES KAUJAS ZONĀ"));
				break;

			case 56: // RMB
				Text = FText::FromString(TEXT("RMB"));
				break;

			case 57: // Reload
				Text = FText::FromString(TEXT("Pārlādēt"));
				break;

			case 58: // Reload at any supply post
				Text = FText::FromString(TEXT("Pārlādējiet jebkurā apgādes postenī"));
				break;

			case 59: // Reset Section
				Text = FText::FromString(TEXT("Atiestatīt sadaļu"));
				break;

			case 60: // Resolution
				Text = FText::FromString(TEXT("Izšķirtspēja"));
				break;

			case 61: // Restart
				Text = FText::FromString(TEXT("Sākt no jauna"));
				break;

			case 62: // Resume
				Text = FText::FromString(TEXT("Turpināt"));
				break;

			case 63: // Return to  Post to Reload
				Text = FText::FromString(TEXT("Atgriezieties postenī, lai pārlādētu"));
				break;

			case 64: // Revert
				Text = FText::FromString(TEXT("Atjaunot"));
				break;

			case 65: // SETTINGS
				Text = FText::FromString(TEXT("IESTATĪJUMI"));
				break;

			case 66: // Scope Zoom
				Text = FText::FromString(TEXT("Tēmēkļa tālummaiņa"));
				break;

			case 67: // Section reset. Click Apply to save.
				Text = FText::FromString(TEXT("Sadaļa atiestatīta. Nospiediet Lietot, lai saglabātu."));
				break;

			case 68: // Select
				Text = FText::FromString(TEXT("Izvēlēties"));
				break;

			case 69: // Settings
				Text = FText::FromString(TEXT("Iestatījumi"));
				break;

			case 70: // TARGET DESTROYED
				Text = FText::FromString(TEXT("MĒRĶIS IZNĪCINĀTS"));
				break;

			case 71: // This key is reserved or unsupported.
				Text = FText::FromString(TEXT("Šis taustiņš ir rezervēts vai netiek atbalstīts."));
				break;

			case 72: // Turn Left
				Text = FText::FromString(TEXT("Griezties pa kreisi"));
				break;

			case 73: // Turn Right
				Text = FText::FromString(TEXT("Griezties pa labi"));
				break;

			case 74: // Unlimited
				Text = FText::FromString(TEXT("Neierobežots"));
				break;

			case 75: // Vertical Sync
				Text = FText::FromString(TEXT("Vertikālā sinhronizācija"));
				break;

			case 76: // Window Mode
				Text = FText::FromString(TEXT("Ekrāna režīms"));
				break;

			case 77: // Windowed
				Text = FText::FromString(TEXT("Loga režīms"));
				break;

			case 78: // You betrayed your comrades
				Text = FText::FromString(TEXT("Jūs nodevāt savus biedrus"));
				break;

			case 79: // You betrayed your homeland
				Text = FText::FromString(TEXT("Jūs nodevāt savu dzimteni"));
				break;

			case 80: // You failed to protect your allies.
				Text = FText::FromString(TEXT("Jums neizdevās aizsargāt sabiedrotos."));
				break;

			case 81: // You failed to protect yourself and your allies.
				Text = FText::FromString(TEXT("Jums neizdevās aizsargāt sevi un sabiedrotos."));
				break;

			case 82: // You fled the battlefield! You are a deserter! Your actions cost your allies their lives!
				Text = FText::FromString(TEXT("Jūs aizbēgāt no kaujas lauka! Jūs esat dezertieris! Jūsu rīcības dēļ sabiedrotie zaudēja dzīvību!\nNeviena sabiedroto vienība neizdzīvoja operācijā."));
				break;

			case 83: // You survived and escorted the remaining allied units to safety
				Text = FText::FromString(TEXT("Jūs izdzīvojāt un pavadījāt atlikušās sabiedroto vienības drošībā"));
				break;

			case 84: // You survived and successfully protected all allied units
				Text = FText::FromString(TEXT("Jūs izdzīvojāt un veiksmīgi aizsargājāt visas sabiedroto vienības"));
				break;

			case 85: // H — Toggle Controls Help
				Text = FText::FromString(TEXT("H — Rādīt / paslēpt vadības palīdzību\nLMB — Šaut ar galveno lielgabalu\nSpace — Palaist raķeti\nR — Ieslēgt / izslēgt raķešu pārlādi\nF — Fiksēt / atlaist mērķi (tēmēkļa skatā)"));
				break;

			case 86: // Left Shift — Toggle Scope View
				Text = FText::FromString(TEXT("Kreisais Shift — Pārslēgt tēmēkļa skatu\nTurēt C — Brīvais skats (ārējais skats)\nZ — Pārslēgt tālummaiņu\nTurēt RMB — Tuvināt (tēmēkļa skatā)"));
				break;

			case 87: // W — Move Forward
				Text = FText::FromString(TEXT("W — Braukt uz priekšu\nS — Bremzēt / braukt atpakaļ\nA / D — Griezties pa kreisi / pa labi\nPele — Tēmēt / skatīties apkārt"));
				break;

			case 88: // Scope zoom
				Text = FText::FromString(TEXT("Tēmēkļa tālummaiņa"));
				break;

			case 89: // Fire cannon
				Text = FText::FromString(TEXT("Šaut ar lielgabalu"));
				break;

			case 90: // Launch missile
				Text = FText::FromString(TEXT("Palaist raķeti"));
				break;

			case 91: // Move forward
				Text = FText::FromString(TEXT("Braukt uz priekšu"));
				break;

			case 92: // Turn left
				Text = FText::FromString(TEXT("Pagriezties pa kreisi"));
				break;

			case 93: // Turn right
				Text = FText::FromString(TEXT("Pagriezties pa labi"));
				break;

			case 94: // Switch camera / Zoom in
				Text = FText::FromString(TEXT("Mainīt kameru / Tuvināt"));
				break;

			case 95: // Free look
				Text = FText::FromString(TEXT("Brīvais skats"));
				break;

			case 96: // Lock target
				Text = FText::FromString(TEXT("Fiksēt mērķi"));
				break;

			}
			break;

		case 5: // ZH
			switch (TextIndex)
			{
			case 0: // APEX BARRAGE
				Text = FText::FromString(TEXT("APEX BARRAGE"));
				break;

			case 1: // Aim
				Text = FText::FromString(TEXT("瞄准"));
				break;

			case 2: // Apply
				Text = FText::FromString(TEXT("应用"));
				break;

			case 3: // Audio
				Text = FText::FromString(TEXT("音频"));
				break;

			case 4: // Back
				Text = FText::FromString(TEXT("返回"));
				break;

			case 5: // Borderless (Desktop Resolution)
				Text = FText::FromString(TEXT("无边框（桌面分辨率）"));
				break;

			case 6: // Brake
				Text = FText::FromString(TEXT("刹车"));
				break;

			case 7: // CONTROLS:
				Text = FText::FromString(TEXT("操作："));
				break;

			case 8: // Click Apply to save volume settings.
				Text = FText::FromString(TEXT("点击“应用”保存音量设置。"));
				break;

			case 9: // Click Apply to save your bindings.
				Text = FText::FromString(TEXT("点击“应用”保存按键设置。"));
				break;

			case 10: // Click Apply to save your changes.
				Text = FText::FromString(TEXT("点击“应用”保存更改。"));
				break;

			case 11: // Click Apply to save your language.
				Text = FText::FromString(TEXT("点击“应用”保存语言设置。"));
				break;

			case 12: // Click a binding, then press a key. Esc cancels. Defaults are on the right.
				Text = FText::FromString(TEXT("点击按键绑定，然后按下新按键。Esc 取消。右侧显示默认按键。"));
				break;

			case 13: // Confirm display changes within 15 seconds.
				Text = FText::FromString(TEXT("请在15秒内确认显示设置。"));
				break;

			case 14: // Controls
				Text = FText::FromString(TEXT("操作"));
				break;

			case 15: // Controls Help
				Text = FText::FromString(TEXT("操作帮助"));
				break;

			case 16: // Could not open the main menu.
				Text = FText::FromString(TEXT("无法打开主菜单。"));
				break;

			case 17: // Could not save settings.
				Text = FText::FromString(TEXT("无法保存设置。"));
				break;

			case 18: // Current: {0}
				Text = FText::FromString(TEXT("当前：{0}"));
				break;

			case 19: // Display
				Text = FText::FromString(TEXT("显示"));
				break;

			case 20: // Effects Volume
				Text = FText::FromString(TEXT("音效音量"));
				break;

			case 21: // Exit
				Text = FText::FromString(TEXT("退出"));
				break;

			case 22: // FULL VICTORY
				Text = FText::FromString(TEXT("完全胜利"));
				break;

			case 23: // Fire Cannon
				Text = FText::FromString(TEXT("开炮"));
				break;

			case 24: // Frame Rate Limit
				Text = FText::FromString(TEXT("帧率上限"));
				break;

			case 25: // Free Look
				Text = FText::FromString(TEXT("自由观察"));
				break;

			case 26: // Fullscreen
				Text = FText::FromString(TEXT("全屏"));
				break;

			case 27: // Graphics Quality
				Text = FText::FromString(TEXT("画质"));
				break;

			case 28: // High
				Text = FText::FromString(TEXT("高"));
				break;

			case 29: // Keep
				Text = FText::FromString(TEXT("保留"));
				break;

			case 30: // Keep these display settings?
				Text = FText::FromString(TEXT("保留这些显示设置？"));
				break;

			case 31: // Keep these display settings? Reverting in {0} seconds.
				Text = FText::FromString(TEXT("保留这些显示设置？将在{0}秒后还原。"));
				break;

			case 32: // Key {0} is already in use.
				Text = FText::FromString(TEXT("按键{0}已被使用。"));
				break;

			case 33: // LMB
				Text = FText::FromString(TEXT("鼠标左键"));
				break;

			case 34: // Language
				Text = FText::FromString(TEXT("语言"));
				break;

			case 35: // Launch Missile
				Text = FText::FromString(TEXT("发射导弹"));
				break;

			case 36: // Loading...
				Text = FText::FromString(TEXT("加载中……"));
				break;

			case 37: // Lock Target
				Text = FText::FromString(TEXT("锁定目标"));
				break;

			case 38: // Low
				Text = FText::FromString(TEXT("低"));
				break;

			case 39: // MISSION FAILED
				Text = FText::FromString(TEXT("任务失败"));
				break;

			case 40: // MMB
				Text = FText::FromString(TEXT("鼠标中键"));
				break;

			case 41: // Main Menu
				Text = FText::FromString(TEXT("主菜单"));
				break;

			case 42: // Main menu class is not assigned.
				Text = FText::FromString(TEXT("未指定主菜单类。"));
				break;

			case 43: // Master Volume
				Text = FText::FromString(TEXT("主音量"));
				break;

			case 44: // Medium
				Text = FText::FromString(TEXT("中"));
				break;

			case 45: // Move Backward
				Text = FText::FromString(TEXT("后退"));
				break;

			case 46: // Move Forward
				Text = FText::FromString(TEXT("前进"));
				break;

			case 47: // Music Volume
				Text = FText::FromString(TEXT("音乐音量"));
				break;

			case 48: // PARTIAL VICTORY
				Text = FText::FromString(TEXT("部分胜利"));
				break;

			case 49: // Pause
				Text = FText::FromString(TEXT("暂停"));
				break;

			case 50: // Play
				Text = FText::FromString(TEXT("开始游戏"));
				break;

			case 51: // Please wait
				Text = FText::FromString(TEXT("请稍候"));
				break;

			case 52: // Press a key...
				Text = FText::FromString(TEXT("请按下一个按键……"));
				break;

			case 53: // Previous display settings restored.
				Text = FText::FromString(TEXT("已还原之前的显示设置。"));
				break;

			case 54: // Protect the allied convoy!
				Text = FText::FromString(TEXT("保护盟军车队！"));
				break;

			case 55: // RETURN TO THE COMBAT AREA
				Text = FText::FromString(TEXT("返回战斗区域"));
				break;

			case 56: // RMB
				Text = FText::FromString(TEXT("鼠标右键"));
				break;

			case 57: // Reload
				Text = FText::FromString(TEXT("装填弹药"));
				break;

			case 58: // Reload at any supply post
				Text = FText::FromString(TEXT("可在任意补给站装填弹药"));
				break;

			case 59: // Reset Section
				Text = FText::FromString(TEXT("重置此页"));
				break;

			case 60: // Resolution
				Text = FText::FromString(TEXT("分辨率"));
				break;

			case 61: // Restart
				Text = FText::FromString(TEXT("重新开始"));
				break;

			case 62: // Resume
				Text = FText::FromString(TEXT("继续游戏"));
				break;

			case 63: // Return to  Post to Reload
				Text = FText::FromString(TEXT("返回补给站装填弹药"));
				break;

			case 64: // Revert
				Text = FText::FromString(TEXT("还原"));
				break;

			case 65: // SETTINGS
				Text = FText::FromString(TEXT("设置"));
				break;

			case 66: // Scope Zoom
				Text = FText::FromString(TEXT("瞄准镜缩放"));
				break;

			case 67: // Section reset. Click Apply to save.
				Text = FText::FromString(TEXT("此页已重置。点击“应用”保存。"));
				break;

			case 68: // Select
				Text = FText::FromString(TEXT("选择"));
				break;

			case 69: // Settings
				Text = FText::FromString(TEXT("设置"));
				break;

			case 70: // TARGET DESTROYED
				Text = FText::FromString(TEXT("目标已摧毁"));
				break;

			case 71: // This key is reserved or unsupported.
				Text = FText::FromString(TEXT("此按键已保留或不受支持。"));
				break;

			case 72: // Turn Left
				Text = FText::FromString(TEXT("左转"));
				break;

			case 73: // Turn Right
				Text = FText::FromString(TEXT("右转"));
				break;

			case 74: // Unlimited
				Text = FText::FromString(TEXT("不限"));
				break;

			case 75: // Vertical Sync
				Text = FText::FromString(TEXT("垂直同步"));
				break;

			case 76: // Window Mode
				Text = FText::FromString(TEXT("窗口模式"));
				break;

			case 77: // Windowed
				Text = FText::FromString(TEXT("窗口化"));
				break;

			case 78: // You betrayed your comrades
				Text = FText::FromString(TEXT("你背叛了战友"));
				break;

			case 79: // You betrayed your homeland
				Text = FText::FromString(TEXT("你背叛了祖国"));
				break;

			case 80: // You failed to protect your allies.
				Text = FText::FromString(TEXT("你未能保护盟军。"));
				break;

			case 81: // You failed to protect yourself and your allies.
				Text = FText::FromString(TEXT("你未能保护自己和盟军。"));
				break;

			case 82: // You fled the battlefield! You are a deserter! Your actions cost your allies their lives!
				Text = FText::FromString(TEXT("你逃离了战场！你是逃兵！你的行为使盟军付出了生命的代价！\n本次行动中没有任何盟军单位生还。"));
				break;

			case 83: // You survived and escorted the remaining allied units to safety
				Text = FText::FromString(TEXT("你成功生还，并护送幸存的盟军部队抵达安全地点"));
				break;

			case 84: // You survived and successfully protected all allied units
				Text = FText::FromString(TEXT("你成功生还，并保护了所有盟军部队"));
				break;

			case 85: // H — Toggle Controls Help
				Text = FText::FromString(TEXT("H — 显示／隐藏操作帮助\n鼠标左键 — 主炮射击\n空格 — 发射导弹\nR — 开始／停止导弹装填\nF — 锁定／取消锁定目标（瞄准镜视角）"));
				break;

			case 86: // Left Shift — Toggle Scope View
				Text = FText::FromString(TEXT("左Shift — 切换瞄准镜视角\n按住C — 自由观察（外部视角）\nZ — 切换缩放\n按住鼠标右键 — 放大（瞄准镜视角）"));
				break;

			case 87: // W — Move Forward
				Text = FText::FromString(TEXT("W — 前进\nS — 刹车／后退\nA / D — 左转／右转\n鼠标 — 瞄准／观察"));
				break;

			case 88: // Scope zoom
				Text = FText::FromString(TEXT("瞄准镜缩放"));
				break;

			case 89: // Fire cannon
				Text = FText::FromString(TEXT("机炮射击"));
				break;

			case 90: // Launch missile
				Text = FText::FromString(TEXT("发射导弹"));
				break;

			case 91: // Move forward
				Text = FText::FromString(TEXT("前进"));
				break;

			case 92: // Turn left
				Text = FText::FromString(TEXT("左转"));
				break;

			case 93: // Turn right
				Text = FText::FromString(TEXT("右转"));
				break;

			case 94: // Switch camera / Zoom in
				Text = FText::FromString(TEXT("切换视角 / 放大"));
				break;

			case 95: // Free look
				Text = FText::FromString(TEXT("自由观察"));
				break;

			case 96: // Lock target
				Text = FText::FromString(TEXT("锁定目标"));
				break;

			}
			break;

		case 6: // ES
			switch (TextIndex)
			{
			case 0: // APEX BARRAGE
				Text = FText::FromString(TEXT("APEX BARRAGE"));
				break;

			case 1: // Aim
				Text = FText::FromString(TEXT("Apuntar"));
				break;

			case 2: // Apply
				Text = FText::FromString(TEXT("Aplicar"));
				break;

			case 3: // Audio
				Text = FText::FromString(TEXT("Audio"));
				break;

			case 4: // Back
				Text = FText::FromString(TEXT("Volver"));
				break;

			case 5: // Borderless (Desktop Resolution)
				Text = FText::FromString(TEXT("Sin bordes (resolución del escritorio)"));
				break;

			case 6: // Brake
				Text = FText::FromString(TEXT("Frenar"));
				break;

			case 7: // CONTROLS:
				Text = FText::FromString(TEXT("CONTROLES:"));
				break;

			case 8: // Click Apply to save volume settings.
				Text = FText::FromString(TEXT("Pulsa Aplicar para guardar el volumen."));
				break;

			case 9: // Click Apply to save your bindings.
				Text = FText::FromString(TEXT("Pulsa Aplicar para guardar las teclas."));
				break;

			case 10: // Click Apply to save your changes.
				Text = FText::FromString(TEXT("Pulsa Aplicar para guardar los cambios."));
				break;

			case 11: // Click Apply to save your language.
				Text = FText::FromString(TEXT("Pulsa Aplicar para guardar el idioma."));
				break;

			case 12: // Click a binding, then press a key. Esc cancels. Defaults are on the right.
				Text = FText::FromString(TEXT("Selecciona una acción y pulsa una tecla. Esc cancela. Las teclas predeterminadas aparecen a la derecha."));
				break;

			case 13: // Confirm display changes within 15 seconds.
				Text = FText::FromString(TEXT("Confirma los cambios de pantalla en 15 segundos."));
				break;

			case 14: // Controls
				Text = FText::FromString(TEXT("Controles"));
				break;

			case 15: // Controls Help
				Text = FText::FromString(TEXT("Ayuda de controles"));
				break;

			case 16: // Could not open the main menu.
				Text = FText::FromString(TEXT("No se pudo abrir el menú principal."));
				break;

			case 17: // Could not save settings.
				Text = FText::FromString(TEXT("No se pudieron guardar los ajustes."));
				break;

			case 18: // Current: {0}
				Text = FText::FromString(TEXT("Actual: {0}"));
				break;

			case 19: // Display
				Text = FText::FromString(TEXT("Pantalla"));
				break;

			case 20: // Effects Volume
				Text = FText::FromString(TEXT("Volumen de efectos"));
				break;

			case 21: // Exit
				Text = FText::FromString(TEXT("Salir"));
				break;

			case 22: // FULL VICTORY
				Text = FText::FromString(TEXT("VICTORIA TOTAL"));
				break;

			case 23: // Fire Cannon
				Text = FText::FromString(TEXT("Disparar el cañón"));
				break;

			case 24: // Frame Rate Limit
				Text = FText::FromString(TEXT("Límite de fotogramas"));
				break;

			case 25: // Free Look
				Text = FText::FromString(TEXT("Vista libre"));
				break;

			case 26: // Fullscreen
				Text = FText::FromString(TEXT("Pantalla completa"));
				break;

			case 27: // Graphics Quality
				Text = FText::FromString(TEXT("Calidad gráfica"));
				break;

			case 28: // High
				Text = FText::FromString(TEXT("Alta"));
				break;

			case 29: // Keep
				Text = FText::FromString(TEXT("Mantener"));
				break;

			case 30: // Keep these display settings?
				Text = FText::FromString(TEXT("¿Mantener estos ajustes de pantalla?"));
				break;

			case 31: // Keep these display settings? Reverting in {0} seconds.
				Text = FText::FromString(TEXT("¿Mantener estos ajustes? Se restaurarán en {0} segundos."));
				break;

			case 32: // Key {0} is already in use.
				Text = FText::FromString(TEXT("La tecla {0} ya está en uso."));
				break;

			case 33: // LMB
				Text = FText::FromString(TEXT("LMB"));
				break;

			case 34: // Language
				Text = FText::FromString(TEXT("Idioma"));
				break;

			case 35: // Launch Missile
				Text = FText::FromString(TEXT("Lanzar misil"));
				break;

			case 36: // Loading...
				Text = FText::FromString(TEXT("Cargando…"));
				break;

			case 37: // Lock Target
				Text = FText::FromString(TEXT("Fijar objetivo"));
				break;

			case 38: // Low
				Text = FText::FromString(TEXT("Baja"));
				break;

			case 39: // MISSION FAILED
				Text = FText::FromString(TEXT("MISIÓN FALLIDA"));
				break;

			case 40: // MMB
				Text = FText::FromString(TEXT("MMB"));
				break;

			case 41: // Main Menu
				Text = FText::FromString(TEXT("Menú principal"));
				break;

			case 42: // Main menu class is not assigned.
				Text = FText::FromString(TEXT("No se ha asignado la clase del menú principal."));
				break;

			case 43: // Master Volume
				Text = FText::FromString(TEXT("Volumen general"));
				break;

			case 44: // Medium
				Text = FText::FromString(TEXT("Media"));
				break;

			case 45: // Move Backward
				Text = FText::FromString(TEXT("Retroceder"));
				break;

			case 46: // Move Forward
				Text = FText::FromString(TEXT("Avanzar"));
				break;

			case 47: // Music Volume
				Text = FText::FromString(TEXT("Volumen de música"));
				break;

			case 48: // PARTIAL VICTORY
				Text = FText::FromString(TEXT("VICTORIA PARCIAL"));
				break;

			case 49: // Pause
				Text = FText::FromString(TEXT("Pausa"));
				break;

			case 50: // Play
				Text = FText::FromString(TEXT("Jugar"));
				break;

			case 51: // Please wait
				Text = FText::FromString(TEXT("Espera, por favor"));
				break;

			case 52: // Press a key...
				Text = FText::FromString(TEXT("Pulsa una tecla…"));
				break;

			case 53: // Previous display settings restored.
				Text = FText::FromString(TEXT("Se han restaurado los ajustes de pantalla anteriores."));
				break;

			case 54: // Protect the allied convoy!
				Text = FText::FromString(TEXT("¡Protege el convoy aliado!"));
				break;

			case 55: // RETURN TO THE COMBAT AREA
				Text = FText::FromString(TEXT("VUELVE A LA ZONA DE COMBATE"));
				break;

			case 56: // RMB
				Text = FText::FromString(TEXT("RMB"));
				break;

			case 57: // Reload
				Text = FText::FromString(TEXT("Recargar"));
				break;

			case 58: // Reload at any supply post
				Text = FText::FromString(TEXT("Recarga en cualquier puesto de suministros"));
				break;

			case 59: // Reset Section
				Text = FText::FromString(TEXT("Restablecer sección"));
				break;

			case 60: // Resolution
				Text = FText::FromString(TEXT("Resolución"));
				break;

			case 61: // Restart
				Text = FText::FromString(TEXT("Reiniciar"));
				break;

			case 62: // Resume
				Text = FText::FromString(TEXT("Continuar"));
				break;

			case 63: // Return to  Post to Reload
				Text = FText::FromString(TEXT("Vuelve a un puesto para recargar"));
				break;

			case 64: // Revert
				Text = FText::FromString(TEXT("Revertir"));
				break;

			case 65: // SETTINGS
				Text = FText::FromString(TEXT("AJUSTES"));
				break;

			case 66: // Scope Zoom
				Text = FText::FromString(TEXT("Zoom de la mira"));
				break;

			case 67: // Section reset. Click Apply to save.
				Text = FText::FromString(TEXT("Sección restablecida. Pulsa Aplicar para guardar."));
				break;

			case 68: // Select
				Text = FText::FromString(TEXT("Seleccionar"));
				break;

			case 69: // Settings
				Text = FText::FromString(TEXT("Ajustes"));
				break;

			case 70: // TARGET DESTROYED
				Text = FText::FromString(TEXT("OBJETIVO DESTRUIDO"));
				break;

			case 71: // This key is reserved or unsupported.
				Text = FText::FromString(TEXT("Esta tecla está reservada o no es compatible."));
				break;

			case 72: // Turn Left
				Text = FText::FromString(TEXT("Girar a la izquierda"));
				break;

			case 73: // Turn Right
				Text = FText::FromString(TEXT("Girar a la derecha"));
				break;

			case 74: // Unlimited
				Text = FText::FromString(TEXT("Sin límite"));
				break;

			case 75: // Vertical Sync
				Text = FText::FromString(TEXT("Sincronización vertical"));
				break;

			case 76: // Window Mode
				Text = FText::FromString(TEXT("Modo de pantalla"));
				break;

			case 77: // Windowed
				Text = FText::FromString(TEXT("Ventana"));
				break;

			case 78: // You betrayed your comrades
				Text = FText::FromString(TEXT("Has traicionado a tus compañeros"));
				break;

			case 79: // You betrayed your homeland
				Text = FText::FromString(TEXT("Has traicionado a tu patria"));
				break;

			case 80: // You failed to protect your allies.
				Text = FText::FromString(TEXT("No has logrado proteger a tus aliados."));
				break;

			case 81: // You failed to protect yourself and your allies.
				Text = FText::FromString(TEXT("No has logrado protegerte ni proteger a tus aliados."));
				break;

			case 82: // You fled the battlefield! You are a deserter! Your actions cost your allies their lives!
				Text = FText::FromString(TEXT("¡Has huido del campo de batalla! ¡Eres un desertor! ¡Tus acciones les han costado la vida a tus aliados!\nNinguna unidad aliada sobrevivió a la operación."));
				break;

			case 83: // You survived and escorted the remaining allied units to safety
				Text = FText::FromString(TEXT("Has sobrevivido y escoltado a las unidades aliadas restantes hasta un lugar seguro"));
				break;

			case 84: // You survived and successfully protected all allied units
				Text = FText::FromString(TEXT("Has sobrevivido y protegido a todas las unidades aliadas"));
				break;

			case 85: // H — Toggle Controls Help
				Text = FText::FromString(TEXT("H — Mostrar / ocultar la ayuda\nLMB — Disparar el cañón principal\nEspacio — Lanzar misil\nR — Iniciar / detener la recarga de misiles\nF — Fijar / soltar objetivo (vista de la mira)"));
				break;

			case 86: // Left Shift — Toggle Scope View
				Text = FText::FromString(TEXT("Mayús izquierda — Alternar vista de la mira\nMantener C — Vista libre (vista exterior)\nZ — Cambiar el zoom\nMantener RMB — Acercar (vista de la mira)"));
				break;

			case 87: // W — Move Forward
				Text = FText::FromString(TEXT("W — Avanzar\nS — Frenar / retroceder\nA / D — Girar a la izquierda / derecha\nRatón — Apuntar / mirar alrededor"));
				break;

			case 88: // Scope zoom
				Text = FText::FromString(TEXT("Zoom de la mira"));
				break;

			case 89: // Fire cannon
				Text = FText::FromString(TEXT("Disparar cañón"));
				break;

			case 90: // Launch missile
				Text = FText::FromString(TEXT("Lanzar misil"));
				break;

			case 91: // Move forward
				Text = FText::FromString(TEXT("Avanzar"));
				break;

			case 92: // Turn left
				Text = FText::FromString(TEXT("Girar a la izquierda"));
				break;

			case 93: // Turn right
				Text = FText::FromString(TEXT("Girar a la derecha"));
				break;

			case 94: // Switch camera / Zoom in
				Text = FText::FromString(TEXT("Cambiar cámara / Acercar"));
				break;

			case 95: // Free look
				Text = FText::FromString(TEXT("Vista libre"));
				break;

			case 96: // Lock target
				Text = FText::FromString(TEXT("Fijar objetivo"));
				break;

			}
			break;

		default: // EN
			switch (TextIndex)
			{
			case 0: // APEX BARRAGE
				Text = FText::FromString(TEXT("APEX BARRAGE"));
				break;

			case 1: // Aim
				Text = FText::FromString(TEXT("Aim"));
				break;

			case 2: // Apply
				Text = FText::FromString(TEXT("Apply"));
				break;

			case 3: // Audio
				Text = FText::FromString(TEXT("Audio"));
				break;

			case 4: // Back
				Text = FText::FromString(TEXT("Back"));
				break;

			case 5: // Borderless (Desktop Resolution)
				Text = FText::FromString(TEXT("Borderless (Desktop Resolution)"));
				break;

			case 6: // Brake
				Text = FText::FromString(TEXT("Brake"));
				break;

			case 7: // CONTROLS:
				Text = FText::FromString(TEXT("CONTROLS:"));
				break;

			case 8: // Click Apply to save volume settings.
				Text = FText::FromString(TEXT("Click Apply to save volume settings."));
				break;

			case 9: // Click Apply to save your bindings.
				Text = FText::FromString(TEXT("Click Apply to save your bindings."));
				break;

			case 10: // Click Apply to save your changes.
				Text = FText::FromString(TEXT("Click Apply to save your changes."));
				break;

			case 11: // Click Apply to save your language.
				Text = FText::FromString(TEXT("Click Apply to save your language."));
				break;

			case 12: // Click a binding, then press a key. Esc cancels. Defaults are on the right.
				Text = FText::FromString(TEXT("Click a binding, then press a key. Esc cancels. Defaults are on the right."));
				break;

			case 13: // Confirm display changes within 15 seconds.
				Text = FText::FromString(TEXT("Confirm display changes within 15 seconds."));
				break;

			case 14: // Controls
				Text = FText::FromString(TEXT("Controls"));
				break;

			case 15: // Controls Help
				Text = FText::FromString(TEXT("Controls Help"));
				break;

			case 16: // Could not open the main menu.
				Text = FText::FromString(TEXT("Could not open the main menu."));
				break;

			case 17: // Could not save settings.
				Text = FText::FromString(TEXT("Could not save settings."));
				break;

			case 18: // Current: {0}
				Text = FText::FromString(TEXT("Current: {0}"));
				break;

			case 19: // Display
				Text = FText::FromString(TEXT("Display"));
				break;

			case 20: // Effects Volume
				Text = FText::FromString(TEXT("Effects Volume"));
				break;

			case 21: // Exit
				Text = FText::FromString(TEXT("Exit"));
				break;

			case 22: // FULL VICTORY
				Text = FText::FromString(TEXT("FULL VICTORY"));
				break;

			case 23: // Fire Cannon
				Text = FText::FromString(TEXT("Fire Cannon"));
				break;

			case 24: // Frame Rate Limit
				Text = FText::FromString(TEXT("Frame Rate Limit"));
				break;

			case 25: // Free Look
				Text = FText::FromString(TEXT("Free Look"));
				break;

			case 26: // Fullscreen
				Text = FText::FromString(TEXT("Fullscreen"));
				break;

			case 27: // Graphics Quality
				Text = FText::FromString(TEXT("Graphics Quality"));
				break;

			case 28: // High
				Text = FText::FromString(TEXT("High"));
				break;

			case 29: // Keep
				Text = FText::FromString(TEXT("Keep"));
				break;

			case 30: // Keep these display settings?
				Text = FText::FromString(TEXT("Keep these display settings?"));
				break;

			case 31: // Keep these display settings? Reverting in {0} seconds.
				Text = FText::FromString(TEXT("Keep these display settings? Reverting in {0} seconds."));
				break;

			case 32: // Key {0} is already in use.
				Text = FText::FromString(TEXT("Key {0} is already in use."));
				break;

			case 33: // LMB
				Text = FText::FromString(TEXT("LMB"));
				break;

			case 34: // Language
				Text = FText::FromString(TEXT("Language"));
				break;

			case 35: // Launch Missile
				Text = FText::FromString(TEXT("Launch Missile"));
				break;

			case 36: // Loading...
				Text = FText::FromString(TEXT("Loading..."));
				break;

			case 37: // Lock Target
				Text = FText::FromString(TEXT("Lock Target"));
				break;

			case 38: // Low
				Text = FText::FromString(TEXT("Low"));
				break;

			case 39: // MISSION FAILED
				Text = FText::FromString(TEXT("MISSION FAILED"));
				break;

			case 40: // MMB
				Text = FText::FromString(TEXT("MMB"));
				break;

			case 41: // Main Menu
				Text = FText::FromString(TEXT("Main Menu"));
				break;

			case 42: // Main menu class is not assigned.
				Text = FText::FromString(TEXT("Main menu class is not assigned."));
				break;

			case 43: // Master Volume
				Text = FText::FromString(TEXT("Master Volume"));
				break;

			case 44: // Medium
				Text = FText::FromString(TEXT("Medium"));
				break;

			case 45: // Move Backward
				Text = FText::FromString(TEXT("Move Backward"));
				break;

			case 46: // Move Forward
				Text = FText::FromString(TEXT("Move Forward"));
				break;

			case 47: // Music Volume
				Text = FText::FromString(TEXT("Music Volume"));
				break;

			case 48: // PARTIAL VICTORY
				Text = FText::FromString(TEXT("PARTIAL VICTORY"));
				break;

			case 49: // Pause
				Text = FText::FromString(TEXT("Pause"));
				break;

			case 50: // Play
				Text = FText::FromString(TEXT("Play"));
				break;

			case 51: // Please wait
				Text = FText::FromString(TEXT("Please wait"));
				break;

			case 52: // Press a key...
				Text = FText::FromString(TEXT("Press a key..."));
				break;

			case 53: // Previous display settings restored.
				Text = FText::FromString(TEXT("Previous display settings restored."));
				break;

			case 54: // Protect the allied convoy!
				Text = FText::FromString(TEXT("Protect the allied convoy!"));
				break;

			case 55: // RETURN TO THE COMBAT AREA
				Text = FText::FromString(TEXT("RETURN TO THE COMBAT AREA"));
				break;

			case 56: // RMB
				Text = FText::FromString(TEXT("RMB"));
				break;

			case 57: // Reload
				Text = FText::FromString(TEXT("Reload"));
				break;

			case 58: // Reload at any supply post
				Text = FText::FromString(TEXT("Reload at any supply post"));
				break;

			case 59: // Reset Section
				Text = FText::FromString(TEXT("Reset Section"));
				break;

			case 60: // Resolution
				Text = FText::FromString(TEXT("Resolution"));
				break;

			case 61: // Restart
				Text = FText::FromString(TEXT("Restart"));
				break;

			case 62: // Resume
				Text = FText::FromString(TEXT("Resume"));
				break;

			case 63: // Return to  Post to Reload
				Text = FText::FromString(TEXT("Return to  Post to Reload"));
				break;

			case 64: // Revert
				Text = FText::FromString(TEXT("Revert"));
				break;

			case 65: // SETTINGS
				Text = FText::FromString(TEXT("SETTINGS"));
				break;

			case 66: // Scope Zoom
				Text = FText::FromString(TEXT("Scope Zoom"));
				break;

			case 67: // Section reset. Click Apply to save.
				Text = FText::FromString(TEXT("Section reset. Click Apply to save."));
				break;

			case 68: // Select
				Text = FText::FromString(TEXT("Select"));
				break;

			case 69: // Settings
				Text = FText::FromString(TEXT("Settings"));
				break;

			case 70: // TARGET DESTROYED
				Text = FText::FromString(TEXT("TARGET DESTROYED"));
				break;

			case 71: // This key is reserved or unsupported.
				Text = FText::FromString(TEXT("This key is reserved or unsupported."));
				break;

			case 72: // Turn Left
				Text = FText::FromString(TEXT("Turn Left"));
				break;

			case 73: // Turn Right
				Text = FText::FromString(TEXT("Turn Right"));
				break;

			case 74: // Unlimited
				Text = FText::FromString(TEXT("Unlimited"));
				break;

			case 75: // Vertical Sync
				Text = FText::FromString(TEXT("Vertical Sync"));
				break;

			case 76: // Window Mode
				Text = FText::FromString(TEXT("Window Mode"));
				break;

			case 77: // Windowed
				Text = FText::FromString(TEXT("Windowed"));
				break;

			case 78: // You betrayed your comrades
				Text = FText::FromString(TEXT("You betrayed your comrades"));
				break;

			case 79: // You betrayed your homeland
				Text = FText::FromString(TEXT("You betrayed your homeland"));
				break;

			case 80: // You failed to protect your allies.
				Text = FText::FromString(TEXT("You failed to protect your allies."));
				break;

			case 81: // You failed to protect yourself and your allies.
				Text = FText::FromString(TEXT("You failed to protect yourself and your allies."));
				break;

			case 82: // You fled the battlefield! You are a deserter! Your actions cost your allies their lives!
				Text = FText::FromString(TEXT("You fled the battlefield! You are a deserter! Your actions cost your allies their lives!\nNo allied units survived the operation"));
				break;

			case 83: // You survived and escorted the remaining allied units to safety
				Text = FText::FromString(TEXT("You survived and escorted the remaining allied units to safety"));
				break;

			case 84: // You survived and successfully protected all allied units
				Text = FText::FromString(TEXT("You survived and successfully protected all allied units"));
				break;

			case 85: // H — Toggle Controls Help
				Text = FText::FromString(TEXT("H — Toggle Controls Help\nLMB — Fire Main Gun\nSpace — Launch Missile\nR — Toggle Missile Reload\nF — Lock / Unlock Target (Scope View)"));
				break;

			case 86: // Left Shift — Toggle Scope View
				Text = FText::FromString(TEXT("Left Shift — Toggle Scope View\nHold C — Free Look (External View)\nZ — Toggle Zoom\nHold RMB — Zoom In (Scope View)"));
				break;

			case 87: // W — Move Forward
				Text = FText::FromString(TEXT("W — Move Forward\nS — Brake / Reverse\nA / D — Steer Left / Right\nMouse — Aim / Look Around"));
				break;

			case 88: // Scope zoom
				Text = FText::FromString(TEXT("Scope zoom"));
				break;

			case 89: // Fire cannon
				Text = FText::FromString(TEXT("Fire cannon"));
				break;

			case 90: // Launch missile
				Text = FText::FromString(TEXT("Launch missile"));
				break;

			case 91: // Move forward
				Text = FText::FromString(TEXT("Move forward"));
				break;

			case 92: // Turn left
				Text = FText::FromString(TEXT("Turn left"));
				break;

			case 93: // Turn right
				Text = FText::FromString(TEXT("Turn right"));
				break;

			case 94: // Switch camera / Zoom in
				Text = FText::FromString(TEXT("Switch camera / Zoom in"));
				break;

			case 95: // Free look
				Text = FText::FromString(TEXT("Free look"));
				break;

			case 96: // Lock target
				Text = FText::FromString(TEXT("Lock target"));
				break;

			}
			break;

		}

		return Text;
	}


	int32 FindGameTextIndex(const FString& Value)
	{
		// Cache all phrases so Apply recognizes text in the previously selected language.
		static const TArray<TPair<FString, int32>> Labels = []
		{
			TArray<TPair<FString, int32>> Result;
			Result.Reserve(GameTextCount * 6);

			// Prefer exact English sources before matching an existing translation.
			for (int32 Index = 0; Index < GameTextCount; ++Index)
				Result.Emplace(ManualGameText(Index, 1).ToString(), Index);

			for (int32 Index = 0; Index < GameTextCount; ++Index)
				for (int32 Language = 2; Language <= 6; ++Language)
					Result.Emplace(ManualGameText(Index, Language).ToString(), Index);

			return Result;
		}();

		for (const auto& Label : Labels)
			if (Label.Key.Equals(Value, ESearchCase::CaseSensitive)) return Label.Value;

		return INDEX_NONE;
	}
}


// Translate explicit game strings without changing Unreal's global culture.
FText UGameTranslationsFunctionLibrary::TranslateText(FText Source)
{
	const FString Value = Source.ToString().Replace(TEXT("\r"), TEXT(""));
	if (Value.IsEmpty() || Value.IsNumeric()) return Source;
	const int32 TextIndex = FindGameTextIndex(Value);
	if (TextIndex == INDEX_NONE) return Source;
	return ManualGameText(TextIndex, LanguageNum);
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
