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

	else if (Language == FName(TEXT("BS"))) LanguageNum = 7;

	else if (Language == FName(TEXT("PT"))) LanguageNum = 8;

	else if (Language == FName(TEXT("SQ"))) LanguageNum = 9;

	else if (Language == FName(TEXT("SK"))) LanguageNum = 10;

	else if (Language == FName(TEXT("CS"))) LanguageNum = 11;

	else if (Language == FName(TEXT("HU"))) LanguageNum = 12;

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

	case 7: // BS
		Play = FText::FromString(TEXT("Igraj"));
		Settings = FText::FromString(TEXT("Postavke"));
		Exit = FText::FromString(TEXT("Izlaz"));
		break;

	case 8: // PT
		Play = FText::FromString(TEXT("Jogar"));
		Settings = FText::FromString(TEXT("Definições"));
		Exit = FText::FromString(TEXT("Sair"));
		break;

	case 9: // SQ
		Play = FText::FromString(TEXT("Luaj"));
		Settings = FText::FromString(TEXT("Cilësimet"));
		Exit = FText::FromString(TEXT("Dil"));
		break;

	case 10: // SK
		Play = FText::FromString(TEXT("Hrať"));
		Settings = FText::FromString(TEXT("Nastavenia"));
		Exit = FText::FromString(TEXT("Ukončiť"));
		break;

	case 11: // CS
		Play = FText::FromString(TEXT("Hrát"));
		Settings = FText::FromString(TEXT("Nastavení"));
		Exit = FText::FromString(TEXT("Ukončit"));
		break;

	case 12: // HU
		Play = FText::FromString(TEXT("Játék indítása"));
		Settings = FText::FromString(TEXT("Beállítások"));
		Exit = FText::FromString(TEXT("Kilépés"));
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

	case 7: // BS
		Audio = FText::FromString(TEXT("Zvuk"));
		Controls = FText::FromString(TEXT("Kontrole"));
		Display = FText::FromString(TEXT("Prikaz"));
		Language = FText::FromString(TEXT("Jezik"));
		break;

	case 8: // PT
		Audio = FText::FromString(TEXT("Áudio"));
		Controls = FText::FromString(TEXT("Controlos"));
		Display = FText::FromString(TEXT("Imagem"));
		Language = FText::FromString(TEXT("Idioma"));
		break;

	case 9: // SQ
		Audio = FText::FromString(TEXT("Zëri"));
		Controls = FText::FromString(TEXT("Kontrollet"));
		Display = FText::FromString(TEXT("Ekrani"));
		Language = FText::FromString(TEXT("Gjuha"));
		break;

	case 10: // SK
		Audio = FText::FromString(TEXT("Zvuk"));
		Controls = FText::FromString(TEXT("Ovládanie"));
		Display = FText::FromString(TEXT("Zobrazenie"));
		Language = FText::FromString(TEXT("Jazyk"));
		break;

	case 11: // CS
		Audio = FText::FromString(TEXT("Zvuk"));
		Controls = FText::FromString(TEXT("Ovládání"));
		Display = FText::FromString(TEXT("Zobrazení"));
		Language = FText::FromString(TEXT("Jazyk"));
		break;

	case 12: // HU
		Audio = FText::FromString(TEXT("Hang"));
		Controls = FText::FromString(TEXT("Irányítás"));
		Display = FText::FromString(TEXT("Megjelenítés"));
		Language = FText::FromString(TEXT("Nyelv"));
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

	case 7: // BS
		ScopeZoom = FText::FromString(TEXT("Uvećanje nišana"));
		FireCannon = FText::FromString(TEXT("Pucanje iz topa"));
		LaunchMissile = FText::FromString(TEXT("Lansiranje rakete"));
		MoveForward = FText::FromString(TEXT("Kretanje naprijed"));
		TurnLeft = FText::FromString(TEXT("Skretanje lijevo"));
		TurnRight = FText::FromString(TEXT("Skretanje desno"));
		Reload = FText::FromString(TEXT("Punjenje municije"));
		Brake = FText::FromString(TEXT("Kočenje"));
		SwitchCamera_ZoomIn = FText::FromString(TEXT("Promjena kamere / Uvećanje"));
		Aim = FText::FromString(TEXT("Nišanjenje"));
		FreeLook = FText::FromString(TEXT("Slobodan pogled"));
		LockTarget = FText::FromString(TEXT("Zaključavanje cilja"));
		break;

	case 8: // PT
		ScopeZoom = FText::FromString(TEXT("Zoom da mira"));
		FireCannon = FText::FromString(TEXT("Disparar canhão"));
		LaunchMissile = FText::FromString(TEXT("Lançar míssil"));
		MoveForward = FText::FromString(TEXT("Avançar"));
		TurnLeft = FText::FromString(TEXT("Virar à esquerda"));
		TurnRight = FText::FromString(TEXT("Virar à direita"));
		Reload = FText::FromString(TEXT("Recarregar"));
		Brake = FText::FromString(TEXT("Travar"));
		SwitchCamera_ZoomIn = FText::FromString(TEXT("Mudar câmara / Ampliar"));
		Aim = FText::FromString(TEXT("Apontar"));
		FreeLook = FText::FromString(TEXT("Olhar livre"));
		LockTarget = FText::FromString(TEXT("Fixar alvo"));
		break;

	case 9: // SQ
		ScopeZoom = FText::FromString(TEXT("Zmadhimi i shënjestrës"));
		FireCannon = FText::FromString(TEXT("Qëllo me top"));
		LaunchMissile = FText::FromString(TEXT("Lësho raketën"));
		MoveForward = FText::FromString(TEXT("Lëviz përpara"));
		TurnLeft = FText::FromString(TEXT("Kthehu majtas"));
		TurnRight = FText::FromString(TEXT("Kthehu djathtas"));
		Reload = FText::FromString(TEXT("Rimbush"));
		Brake = FText::FromString(TEXT("Freno"));
		SwitchCamera_ZoomIn = FText::FromString(TEXT("Ndrysho kamerën / Zmadho"));
		Aim = FText::FromString(TEXT("Shënjestro"));
		FreeLook = FText::FromString(TEXT("Vështrim i lirë"));
		LockTarget = FText::FromString(TEXT("Kyç objektivin"));
		break;

	case 10: // SK
		ScopeZoom = FText::FromString(TEXT("Priblíženie zameriavača"));
		FireCannon = FText::FromString(TEXT("Streľba z kanóna"));
		LaunchMissile = FText::FromString(TEXT("Odpálenie rakety"));
		MoveForward = FText::FromString(TEXT("Pohyb dopredu"));
		TurnLeft = FText::FromString(TEXT("Zatáčanie doľava"));
		TurnRight = FText::FromString(TEXT("Zatáčanie doprava"));
		Reload = FText::FromString(TEXT("Prebíjanie"));
		Brake = FText::FromString(TEXT("Brzdenie"));
		SwitchCamera_ZoomIn = FText::FromString(TEXT("Zmena kamery / Priblíženie"));
		Aim = FText::FromString(TEXT("Mierenie"));
		FreeLook = FText::FromString(TEXT("Voľný pohľad"));
		LockTarget = FText::FromString(TEXT("Zamknutie cieľa"));
		break;

	case 11: // CS
		ScopeZoom = FText::FromString(TEXT("Přiblížení zaměřovače"));
		FireCannon = FText::FromString(TEXT("Střelba z kanónu"));
		LaunchMissile = FText::FromString(TEXT("Odpálení rakety"));
		MoveForward = FText::FromString(TEXT("Pohyb vpřed"));
		TurnLeft = FText::FromString(TEXT("Zatáčení doleva"));
		TurnRight = FText::FromString(TEXT("Zatáčení doprava"));
		Reload = FText::FromString(TEXT("Přebíjení"));
		Brake = FText::FromString(TEXT("Brzdění"));
		SwitchCamera_ZoomIn = FText::FromString(TEXT("Změna kamery / Přiblížení"));
		Aim = FText::FromString(TEXT("Míření"));
		FreeLook = FText::FromString(TEXT("Volný pohled"));
		LockTarget = FText::FromString(TEXT("Zamknutí cíle"));
		break;

	case 12: // HU
		ScopeZoom = FText::FromString(TEXT("Irányzék nagyítása"));
		FireCannon = FText::FromString(TEXT("Ágyútűz"));
		LaunchMissile = FText::FromString(TEXT("Rakétaindítás"));
		MoveForward = FText::FromString(TEXT("Előremenet"));
		TurnLeft = FText::FromString(TEXT("Balra fordulás"));
		TurnRight = FText::FromString(TEXT("Jobbra fordulás"));
		Reload = FText::FromString(TEXT("Újratöltés"));
		Brake = FText::FromString(TEXT("Fékezés"));
		SwitchCamera_ZoomIn = FText::FromString(TEXT("Kameraváltás / Nagyítás"));
		Aim = FText::FromString(TEXT("Célzás"));
		FreeLook = FText::FromString(TEXT("Szabad nézet"));
		LockTarget = FText::FromString(TEXT("Célpont befogása"));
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

	case 7: // BS
		switch (Result)
		{
		case EGameMissionResult::PartialVictory:
			MissionEnd = FText::FromString(TEXT("DJELOMIČNA POBJEDA"));
			Reason = FText::FromString(TEXT("Preživjeli ste i otpratili preostale savezničke jedinice na sigurno"));
			break;
		case EGameMissionResult::FullVictory:
			MissionEnd = FText::FromString(TEXT("POTPUNA POBJEDA"));
			Reason = FText::FromString(TEXT("Preživjeli ste i otpratili sve savezničke jedinice na sigurno. Nijedna saveznička jedinica nije izgubljena"));
			break;
		default: // Defeat
			MissionEnd = FText::FromString(TEXT("MISIJA NIJE USPJELA"));
			Reason = FText::FromString(TEXT("Ciljevi misije nisu ostvareni"));
			break;
		}
		break;

	case 8: // PT
		switch (Result)
		{
		case EGameMissionResult::PartialVictory:
			MissionEnd = FText::FromString(TEXT("VITÓRIA PARCIAL"));
			Reason = FText::FromString(TEXT("Sobreviveste e escoltaste as restantes unidades aliadas até um local seguro"));
			break;
		case EGameMissionResult::FullVictory:
			MissionEnd = FText::FromString(TEXT("VITÓRIA TOTAL"));
			Reason = FText::FromString(TEXT("Sobreviveste e escoltaste todas as unidades aliadas até um local seguro. Não se perdeu nenhuma unidade aliada"));
			break;
		default: // Defeat
			MissionEnd = FText::FromString(TEXT("MISSÃO FALHADA"));
			Reason = FText::FromString(TEXT("Os objetivos da missão não foram cumpridos"));
			break;
		}
		break;

	case 9: // SQ
		switch (Result)
		{
		case EGameMissionResult::PartialVictory:
			MissionEnd = FText::FromString(TEXT("FITORE E PJESSHME"));
			Reason = FText::FromString(TEXT("Mbijetove dhe shoqërove njësitë aleate të mbetura drejt sigurisë"));
			break;
		case EGameMissionResult::FullVictory:
			MissionEnd = FText::FromString(TEXT("FITORE E PLOTË"));
			Reason = FText::FromString(TEXT("Mbijetove dhe shoqërove të gjitha njësitë aleate drejt sigurisë. Nuk u humb asnjë njësi aleate"));
			break;
		default: // Defeat
			MissionEnd = FText::FromString(TEXT("MISIONI DËSHTOI"));
			Reason = FText::FromString(TEXT("Objektivat e misionit nuk u përmbushën"));
			break;
		}
		break;

	case 10: // SK
		switch (Result)
		{
		case EGameMissionResult::PartialVictory:
			MissionEnd = FText::FromString(TEXT("ČIASTOČNÉ VÍŤAZSTVO"));
			Reason = FText::FromString(TEXT("Prežil si a odviedol zostávajúce spojenecké jednotky do bezpečia"));
			break;
		case EGameMissionResult::FullVictory:
			MissionEnd = FText::FromString(TEXT("ÚPLNÉ VÍŤAZSTVO"));
			Reason = FText::FromString(TEXT("Prežil si a odviedol všetky spojenecké jednotky do bezpečia. Žiadna spojenecká jednotka nebola stratená"));
			break;
		default: // Defeat
			MissionEnd = FText::FromString(TEXT("MISIA ZLYHALA"));
			Reason = FText::FromString(TEXT("Ciele misie neboli splnené"));
			break;
		}
		break;

	case 11: // CS
		switch (Result)
		{
		case EGameMissionResult::PartialVictory:
			MissionEnd = FText::FromString(TEXT("ČÁSTEČNÉ VÍTĚZSTVÍ"));
			Reason = FText::FromString(TEXT("Přežil jsi a doprovodil zbývající spojenecké jednotky do bezpečí"));
			break;
		case EGameMissionResult::FullVictory:
			MissionEnd = FText::FromString(TEXT("ÚPLNÉ VÍTĚZSTVÍ"));
			Reason = FText::FromString(TEXT("Přežil jsi a doprovodil všechny spojenecké jednotky do bezpečí. Žádná spojenecká jednotka nebyla ztracena"));
			break;
		default: // Defeat
			MissionEnd = FText::FromString(TEXT("MISE SELHALA"));
			Reason = FText::FromString(TEXT("Cíle mise nebyly splněny"));
			break;
		}
		break;

	case 12: // HU
		switch (Result)
		{
		case EGameMissionResult::PartialVictory:
			MissionEnd = FText::FromString(TEXT("RÉSZLEGES GYŐZELEM"));
			Reason = FText::FromString(TEXT("Túlélted a bevetést, és biztonságba kísérted a megmaradt szövetséges egységeket"));
			break;
		case EGameMissionResult::FullVictory:
			MissionEnd = FText::FromString(TEXT("TELJES GYŐZELEM"));
			Reason = FText::FromString(TEXT("Túlélted a bevetést, és biztonságba kísérted az összes szövetséges egységet. Egyetlen szövetséges egység sem veszett oda"));
			break;
		default: // Defeat
			MissionEnd = FText::FromString(TEXT("SIKERTELEN KÜLDETÉS"));
			Reason = FText::FromString(TEXT("A küldetés céljai nem teljesültek"));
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

		case 7: // BS
			switch (TextIndex)
			{
			case 0: // APEX BARRAGE
				Text = FText::FromString(TEXT("APEX BARRAGE"));
				break;

			case 1: // Aim
				Text = FText::FromString(TEXT("Nišanjenje"));
				break;

			case 2: // Apply
				Text = FText::FromString(TEXT("Primijeni"));
				break;

			case 3: // Audio
				Text = FText::FromString(TEXT("Zvuk"));
				break;

			case 4: // Back
				Text = FText::FromString(TEXT("Nazad"));
				break;

			case 5: // Borderless (Desktop Resolution)
				Text = FText::FromString(TEXT("Bez okvira (rezolucija radne površine)"));
				break;

			case 6: // Brake
				Text = FText::FromString(TEXT("Kočenje"));
				break;

			case 7: // CONTROLS:
				Text = FText::FromString(TEXT("KONTROLE:"));
				break;

			case 8: // Click Apply to save volume settings.
				Text = FText::FromString(TEXT("Kliknite Primijeni da sačuvate postavke glasnoće."));
				break;

			case 9: // Click Apply to save your bindings.
				Text = FText::FromString(TEXT("Kliknite Primijeni da sačuvate dodijeljene tipke."));
				break;

			case 10: // Click Apply to save your changes.
				Text = FText::FromString(TEXT("Kliknite Primijeni da sačuvate promjene."));
				break;

			case 11: // Click Apply to save your language.
				Text = FText::FromString(TEXT("Kliknite Primijeni da sačuvate odabrani jezik."));
				break;

			case 12: // Click a binding, then press a key. Esc cancels. Defaults are on the right.
				Text = FText::FromString(TEXT("Kliknite na dodijeljenu tipku, zatim pritisnite novu. Esc otkazuje. Zadane tipke su desno."));
				break;

			case 13: // Confirm display changes within 15 seconds.
				Text = FText::FromString(TEXT("Potvrdite promjene prikaza u roku od 15 sekundi."));
				break;

			case 14: // Controls
				Text = FText::FromString(TEXT("Kontrole"));
				break;

			case 15: // Controls Help
				Text = FText::FromString(TEXT("Pomoć za kontrole"));
				break;

			case 16: // Could not open the main menu.
				Text = FText::FromString(TEXT("Nije moguće otvoriti glavni meni."));
				break;

			case 17: // Could not save settings.
				Text = FText::FromString(TEXT("Nije moguće sačuvati postavke."));
				break;

			case 18: // Current: {0}
				Text = FText::FromString(TEXT("Trenutno: {0}"));
				break;

			case 19: // Display
				Text = FText::FromString(TEXT("Prikaz"));
				break;

			case 20: // Effects Volume
				Text = FText::FromString(TEXT("Glasnoća efekata"));
				break;

			case 21: // Exit
				Text = FText::FromString(TEXT("Izlaz"));
				break;

			case 22: // FULL VICTORY
				Text = FText::FromString(TEXT("POTPUNA POBJEDA"));
				break;

			case 23: // Fire Cannon
				Text = FText::FromString(TEXT("Pucanje iz topa"));
				break;

			case 24: // Frame Rate Limit
				Text = FText::FromString(TEXT("Ograničenje broja sličica"));
				break;

			case 25: // Free Look
				Text = FText::FromString(TEXT("Slobodan pogled"));
				break;

			case 26: // Fullscreen
				Text = FText::FromString(TEXT("Cijeli ekran"));
				break;

			case 27: // Graphics Quality
				Text = FText::FromString(TEXT("Kvalitet grafike"));
				break;

			case 28: // High
				Text = FText::FromString(TEXT("Visoko"));
				break;

			case 29: // Keep
				Text = FText::FromString(TEXT("Zadrži"));
				break;

			case 30: // Keep these display settings?
				Text = FText::FromString(TEXT("Zadržati ove postavke prikaza?"));
				break;

			case 31: // Keep these display settings? Reverting in {0} seconds.
				Text = FText::FromString(TEXT("Zadržati ove postavke prikaza? Vraćanje za {0} sekundi."));
				break;

			case 32: // Key {0} is already in use.
				Text = FText::FromString(TEXT("Tipka {0} je već dodijeljena."));
				break;

			case 33: // LMB
				Text = FText::FromString(TEXT("LMB"));
				break;

			case 34: // Language
				Text = FText::FromString(TEXT("Jezik"));
				break;

			case 35: // Launch Missile
				Text = FText::FromString(TEXT("Lansiranje rakete"));
				break;

			case 36: // Loading...
				Text = FText::FromString(TEXT("Učitavanje..."));
				break;

			case 37: // Lock Target
				Text = FText::FromString(TEXT("Zaključavanje cilja"));
				break;

			case 38: // Low
				Text = FText::FromString(TEXT("Nisko"));
				break;

			case 39: // MISSION FAILED
				Text = FText::FromString(TEXT("MISIJA NIJE USPJELA"));
				break;

			case 40: // MMB
				Text = FText::FromString(TEXT("MMB"));
				break;

			case 41: // Main Menu
				Text = FText::FromString(TEXT("Glavni meni"));
				break;

			case 42: // Main menu class is not assigned.
				Text = FText::FromString(TEXT("Klasa glavnog menija nije dodijeljena."));
				break;

			case 43: // Master Volume
				Text = FText::FromString(TEXT("Glavna glasnoća"));
				break;

			case 44: // Medium
				Text = FText::FromString(TEXT("Srednje"));
				break;

			case 45: // Move Backward
				Text = FText::FromString(TEXT("Kretanje unazad"));
				break;

			case 46: // Move Forward
				Text = FText::FromString(TEXT("Kretanje naprijed"));
				break;

			case 47: // Music Volume
				Text = FText::FromString(TEXT("Glasnoća muzike"));
				break;

			case 48: // PARTIAL VICTORY
				Text = FText::FromString(TEXT("DJELOMIČNA POBJEDA"));
				break;

			case 49: // Pause
				Text = FText::FromString(TEXT("Pauza"));
				break;

			case 50: // Play
				Text = FText::FromString(TEXT("Igraj"));
				break;

			case 51: // Please wait
				Text = FText::FromString(TEXT("Molimo pričekajte"));
				break;

			case 52: // Press a key...
				Text = FText::FromString(TEXT("Pritisnite tipku..."));
				break;

			case 53: // Previous display settings restored.
				Text = FText::FromString(TEXT("Prethodne postavke prikaza su vraćene."));
				break;

			case 54: // Protect the allied convoy!
				Text = FText::FromString(TEXT("Zaštitite saveznički konvoj!"));
				break;

			case 55: // RETURN TO THE COMBAT AREA
				Text = FText::FromString(TEXT("VRATITE SE U BORBENU ZONU"));
				break;

			case 56: // RMB
				Text = FText::FromString(TEXT("RMB"));
				break;

			case 57: // Reload
				Text = FText::FromString(TEXT("Punjenje municije"));
				break;

			case 58: // Reload at any supply post
				Text = FText::FromString(TEXT("Dopunite municiju na bilo kojem opskrbnom punktu"));
				break;

			case 59: // Reset Section
				Text = FText::FromString(TEXT("Vrati odjeljak na zadano"));
				break;

			case 60: // Resolution
				Text = FText::FromString(TEXT("Rezolucija"));
				break;

			case 61: // Restart
				Text = FText::FromString(TEXT("Ponovo pokreni"));
				break;

			case 62: // Resume
				Text = FText::FromString(TEXT("Nastavi"));
				break;

			case 63: // Return to  Post to Reload
				Text = FText::FromString(TEXT("Vratite se na opskrbni punkt da dopunite municiju"));
				break;

			case 64: // Revert
				Text = FText::FromString(TEXT("Vrati promjene"));
				break;

			case 65: // SETTINGS
				Text = FText::FromString(TEXT("POSTAVKE"));
				break;

			case 66: // Scope Zoom
				Text = FText::FromString(TEXT("Uvećanje nišana"));
				break;

			case 67: // Section reset. Click Apply to save.
				Text = FText::FromString(TEXT("Odjeljak je vraćen na zadano. Kliknite Primijeni da sačuvate."));
				break;

			case 68: // Select
				Text = FText::FromString(TEXT("Odaberi"));
				break;

			case 69: // Settings
				Text = FText::FromString(TEXT("Postavke"));
				break;

			case 70: // TARGET DESTROYED
				Text = FText::FromString(TEXT("CILJ UNIŠTEN"));
				break;

			case 71: // This key is reserved or unsupported.
				Text = FText::FromString(TEXT("Ova tipka je rezervisana ili nije podržana."));
				break;

			case 72: // Turn Left
				Text = FText::FromString(TEXT("Skretanje lijevo"));
				break;

			case 73: // Turn Right
				Text = FText::FromString(TEXT("Skretanje desno"));
				break;

			case 74: // Unlimited
				Text = FText::FromString(TEXT("Neograničeno"));
				break;

			case 75: // Vertical Sync
				Text = FText::FromString(TEXT("Vertikalna sinhronizacija"));
				break;

			case 76: // Window Mode
				Text = FText::FromString(TEXT("Režim prozora"));
				break;

			case 77: // Windowed
				Text = FText::FromString(TEXT("U prozoru"));
				break;

			case 78: // You betrayed your comrades
				Text = FText::FromString(TEXT("Izdali ste svoje saborce"));
				break;

			case 79: // You betrayed your homeland
				Text = FText::FromString(TEXT("Izdali ste svoju domovinu"));
				break;

			case 80: // You failed to protect your allies.
				Text = FText::FromString(TEXT("Niste uspjeli zaštititi svoje saveznike."));
				break;

			case 81: // You failed to protect yourself and your allies.
				Text = FText::FromString(TEXT("Niste uspjeli zaštititi sebe i svoje saveznike."));
				break;

			case 82: // You fled the battlefield! You are a deserter! Your actions cost your allies their lives!
				Text = FText::FromString(TEXT("Pobjegli ste s bojišta! Vi ste dezerter! Vaši postupci su koštali vaše saveznike života!\nNijedna saveznička jedinica nije preživjela operaciju"));
				break;

			case 83: // You survived and escorted the remaining allied units to safety
				Text = FText::FromString(TEXT("Preživjeli ste i otpratili preostale savezničke jedinice na sigurno"));
				break;

			case 84: // You survived and successfully protected all allied units
				Text = FText::FromString(TEXT("Preživjeli ste i uspješno zaštitili sve savezničke jedinice"));
				break;

			case 85: // H — Toggle Controls Help
				Text = FText::FromString(TEXT("H — Prikaži / sakrij pomoć za kontrole\nLMB — Pucaj iz glavnog topa\nSpace — Lansiraj raketu\nR — Uključi / isključi punjenje raketa\nF — Zaključaj / otključaj cilj (pogled kroz nišan)"));
				break;

			case 86: // Left Shift — Toggle Scope View
				Text = FText::FromString(TEXT("Left Shift — Uključi / isključi pogled kroz nišan\nDrži C — Slobodan pogled (vanjski pogled)\nZ — Promijeni uvećanje\nDrži RMB — Uvećaj (pogled kroz nišan)"));
				break;

			case 87: // W — Move Forward
				Text = FText::FromString(TEXT("W — Kretanje naprijed\nS — Kočenje / vožnja unazad\nA / D — Skretanje lijevo / desno\nMiš — Nišanjenje / osvrtanje"));
				break;

			case 88: // Scope zoom
				Text = FText::FromString(TEXT("Uvećanje nišana"));
				break;

			case 89: // Fire cannon
				Text = FText::FromString(TEXT("Pucanje iz topa"));
				break;

			case 90: // Launch missile
				Text = FText::FromString(TEXT("Lansiranje rakete"));
				break;

			case 91: // Move forward
				Text = FText::FromString(TEXT("Kretanje naprijed"));
				break;

			case 92: // Turn left
				Text = FText::FromString(TEXT("Skretanje lijevo"));
				break;

			case 93: // Turn right
				Text = FText::FromString(TEXT("Skretanje desno"));
				break;

			case 94: // Switch camera / Zoom in
				Text = FText::FromString(TEXT("Promjena kamere / Uvećanje"));
				break;

			case 95: // Free look
				Text = FText::FromString(TEXT("Slobodan pogled"));
				break;

			case 96: // Lock target
				Text = FText::FromString(TEXT("Zaključavanje cilja"));
				break;

			}
			break;

		case 8: // PT
			switch (TextIndex)
			{
			case 0: // APEX BARRAGE
				Text = FText::FromString(TEXT("APEX BARRAGE"));
				break;

			case 1: // Aim
				Text = FText::FromString(TEXT("Apontar"));
				break;

			case 2: // Apply
				Text = FText::FromString(TEXT("Aplicar"));
				break;

			case 3: // Audio
				Text = FText::FromString(TEXT("Áudio"));
				break;

			case 4: // Back
				Text = FText::FromString(TEXT("Voltar"));
				break;

			case 5: // Borderless (Desktop Resolution)
				Text = FText::FromString(TEXT("Sem margens (resolução do ambiente de trabalho)"));
				break;

			case 6: // Brake
				Text = FText::FromString(TEXT("Travar"));
				break;

			case 7: // CONTROLS:
				Text = FText::FromString(TEXT("CONTROLOS:"));
				break;

			case 8: // Click Apply to save volume settings.
				Text = FText::FromString(TEXT("Clique em Aplicar para guardar as definições de volume."));
				break;

			case 9: // Click Apply to save your bindings.
				Text = FText::FromString(TEXT("Clique em Aplicar para guardar as teclas atribuídas."));
				break;

			case 10: // Click Apply to save your changes.
				Text = FText::FromString(TEXT("Clique em Aplicar para guardar as alterações."));
				break;

			case 11: // Click Apply to save your language.
				Text = FText::FromString(TEXT("Clique em Aplicar para guardar o idioma selecionado."));
				break;

			case 12: // Click a binding, then press a key. Esc cancels. Defaults are on the right.
				Text = FText::FromString(TEXT("Clique numa tecla atribuída e prima uma nova tecla. Esc cancela. As teclas predefinidas estão à direita."));
				break;

			case 13: // Confirm display changes within 15 seconds.
				Text = FText::FromString(TEXT("Confirme as alterações de imagem em 15 segundos."));
				break;

			case 14: // Controls
				Text = FText::FromString(TEXT("Controlos"));
				break;

			case 15: // Controls Help
				Text = FText::FromString(TEXT("Ajuda dos controlos"));
				break;

			case 16: // Could not open the main menu.
				Text = FText::FromString(TEXT("Não foi possível abrir o menu principal."));
				break;

			case 17: // Could not save settings.
				Text = FText::FromString(TEXT("Não foi possível guardar as definições."));
				break;

			case 18: // Current: {0}
				Text = FText::FromString(TEXT("Atual: {0}"));
				break;

			case 19: // Display
				Text = FText::FromString(TEXT("Imagem"));
				break;

			case 20: // Effects Volume
				Text = FText::FromString(TEXT("Volume dos efeitos"));
				break;

			case 21: // Exit
				Text = FText::FromString(TEXT("Sair"));
				break;

			case 22: // FULL VICTORY
				Text = FText::FromString(TEXT("VITÓRIA TOTAL"));
				break;

			case 23: // Fire Cannon
				Text = FText::FromString(TEXT("Disparar canhão"));
				break;

			case 24: // Frame Rate Limit
				Text = FText::FromString(TEXT("Limite de fotogramas"));
				break;

			case 25: // Free Look
				Text = FText::FromString(TEXT("Olhar livre"));
				break;

			case 26: // Fullscreen
				Text = FText::FromString(TEXT("Ecrã inteiro"));
				break;

			case 27: // Graphics Quality
				Text = FText::FromString(TEXT("Qualidade gráfica"));
				break;

			case 28: // High
				Text = FText::FromString(TEXT("Alta"));
				break;

			case 29: // Keep
				Text = FText::FromString(TEXT("Manter"));
				break;

			case 30: // Keep these display settings?
				Text = FText::FromString(TEXT("Manter estas definições de imagem?"));
				break;

			case 31: // Keep these display settings? Reverting in {0} seconds.
				Text = FText::FromString(TEXT("Manter estas definições de imagem? A reverter em {0} segundos."));
				break;

			case 32: // Key {0} is already in use.
				Text = FText::FromString(TEXT("A tecla {0} já está atribuída."));
				break;

			case 33: // LMB
				Text = FText::FromString(TEXT("LMB"));
				break;

			case 34: // Language
				Text = FText::FromString(TEXT("Idioma"));
				break;

			case 35: // Launch Missile
				Text = FText::FromString(TEXT("Lançar míssil"));
				break;

			case 36: // Loading...
				Text = FText::FromString(TEXT("A carregar..."));
				break;

			case 37: // Lock Target
				Text = FText::FromString(TEXT("Fixar alvo"));
				break;

			case 38: // Low
				Text = FText::FromString(TEXT("Baixa"));
				break;

			case 39: // MISSION FAILED
				Text = FText::FromString(TEXT("MISSÃO FALHADA"));
				break;

			case 40: // MMB
				Text = FText::FromString(TEXT("MMB"));
				break;

			case 41: // Main Menu
				Text = FText::FromString(TEXT("Menu principal"));
				break;

			case 42: // Main menu class is not assigned.
				Text = FText::FromString(TEXT("A classe do menu principal não está atribuída."));
				break;

			case 43: // Master Volume
				Text = FText::FromString(TEXT("Volume geral"));
				break;

			case 44: // Medium
				Text = FText::FromString(TEXT("Média"));
				break;

			case 45: // Move Backward
				Text = FText::FromString(TEXT("Recuar"));
				break;

			case 46: // Move Forward
				Text = FText::FromString(TEXT("Avançar"));
				break;

			case 47: // Music Volume
				Text = FText::FromString(TEXT("Volume da música"));
				break;

			case 48: // PARTIAL VICTORY
				Text = FText::FromString(TEXT("VITÓRIA PARCIAL"));
				break;

			case 49: // Pause
				Text = FText::FromString(TEXT("Pausa"));
				break;

			case 50: // Play
				Text = FText::FromString(TEXT("Jogar"));
				break;

			case 51: // Please wait
				Text = FText::FromString(TEXT("Aguarde, por favor"));
				break;

			case 52: // Press a key...
				Text = FText::FromString(TEXT("Prima uma tecla..."));
				break;

			case 53: // Previous display settings restored.
				Text = FText::FromString(TEXT("As definições de imagem anteriores foram restauradas."));
				break;

			case 54: // Protect the allied convoy!
				Text = FText::FromString(TEXT("Protege o comboio aliado!"));
				break;

			case 55: // RETURN TO THE COMBAT AREA
				Text = FText::FromString(TEXT("REGRESSA À ZONA DE COMBATE"));
				break;

			case 56: // RMB
				Text = FText::FromString(TEXT("RMB"));
				break;

			case 57: // Reload
				Text = FText::FromString(TEXT("Recarregar"));
				break;

			case 58: // Reload at any supply post
				Text = FText::FromString(TEXT("Reabastece as munições em qualquer posto de abastecimento"));
				break;

			case 59: // Reset Section
				Text = FText::FromString(TEXT("Repor secção"));
				break;

			case 60: // Resolution
				Text = FText::FromString(TEXT("Resolução"));
				break;

			case 61: // Restart
				Text = FText::FromString(TEXT("Reiniciar"));
				break;

			case 62: // Resume
				Text = FText::FromString(TEXT("Continuar"));
				break;

			case 63: // Return to  Post to Reload
				Text = FText::FromString(TEXT("Regressa ao posto para reabastecer as munições"));
				break;

			case 64: // Revert
				Text = FText::FromString(TEXT("Reverter"));
				break;

			case 65: // SETTINGS
				Text = FText::FromString(TEXT("DEFINIÇÕES"));
				break;

			case 66: // Scope Zoom
				Text = FText::FromString(TEXT("Zoom da mira"));
				break;

			case 67: // Section reset. Click Apply to save.
				Text = FText::FromString(TEXT("Secção reposta. Clique em Aplicar para guardar."));
				break;

			case 68: // Select
				Text = FText::FromString(TEXT("Selecionar"));
				break;

			case 69: // Settings
				Text = FText::FromString(TEXT("Definições"));
				break;

			case 70: // TARGET DESTROYED
				Text = FText::FromString(TEXT("ALVO DESTRUÍDO"));
				break;

			case 71: // This key is reserved or unsupported.
				Text = FText::FromString(TEXT("Esta tecla está reservada ou não é suportada."));
				break;

			case 72: // Turn Left
				Text = FText::FromString(TEXT("Virar à esquerda"));
				break;

			case 73: // Turn Right
				Text = FText::FromString(TEXT("Virar à direita"));
				break;

			case 74: // Unlimited
				Text = FText::FromString(TEXT("Sem limite"));
				break;

			case 75: // Vertical Sync
				Text = FText::FromString(TEXT("Sincronização vertical"));
				break;

			case 76: // Window Mode
				Text = FText::FromString(TEXT("Modo de janela"));
				break;

			case 77: // Windowed
				Text = FText::FromString(TEXT("Em janela"));
				break;

			case 78: // You betrayed your comrades
				Text = FText::FromString(TEXT("Traíste os teus camaradas"));
				break;

			case 79: // You betrayed your homeland
				Text = FText::FromString(TEXT("Traíste a tua pátria"));
				break;

			case 80: // You failed to protect your allies.
				Text = FText::FromString(TEXT("Não conseguiste proteger os teus aliados."));
				break;

			case 81: // You failed to protect yourself and your allies.
				Text = FText::FromString(TEXT("Não conseguiste proteger-te a ti nem aos teus aliados."));
				break;

			case 82: // You fled the battlefield! You are a deserter! Your actions cost your allies their lives!
				Text = FText::FromString(TEXT("Fugiste do campo de batalha! És um desertor! As tuas ações custaram a vida aos teus aliados!\nNenhuma unidade aliada sobreviveu à operação"));
				break;

			case 83: // You survived and escorted the remaining allied units to safety
				Text = FText::FromString(TEXT("Sobreviveste e escoltaste as restantes unidades aliadas até um local seguro"));
				break;

			case 84: // You survived and successfully protected all allied units
				Text = FText::FromString(TEXT("Sobreviveste e protegeste todas as unidades aliadas"));
				break;

			case 85: // H — Toggle Controls Help
				Text = FText::FromString(TEXT("H — Mostrar / ocultar ajuda dos controlos\nLMB — Disparar arma principal\nSpace — Lançar míssil\nR — Ativar / desativar recarga de mísseis\nF — Fixar / libertar alvo (vista da mira)"));
				break;

			case 86: // Left Shift — Toggle Scope View
				Text = FText::FromString(TEXT("Left Shift — Ativar / desativar vista da mira\nManter C — Olhar livre (vista exterior)\nZ — Alternar zoom\nManter RMB — Ampliar (vista da mira)"));
				break;

			case 87: // W — Move Forward
				Text = FText::FromString(TEXT("W — Avançar\nS — Travar / recuar\nA / D — Virar à esquerda / direita\nRato — Apontar / olhar em redor"));
				break;

			case 88: // Scope zoom
				Text = FText::FromString(TEXT("Zoom da mira"));
				break;

			case 89: // Fire cannon
				Text = FText::FromString(TEXT("Disparar canhão"));
				break;

			case 90: // Launch missile
				Text = FText::FromString(TEXT("Lançar míssil"));
				break;

			case 91: // Move forward
				Text = FText::FromString(TEXT("Avançar"));
				break;

			case 92: // Turn left
				Text = FText::FromString(TEXT("Virar à esquerda"));
				break;

			case 93: // Turn right
				Text = FText::FromString(TEXT("Virar à direita"));
				break;

			case 94: // Switch camera / Zoom in
				Text = FText::FromString(TEXT("Mudar câmara / Ampliar"));
				break;

			case 95: // Free look
				Text = FText::FromString(TEXT("Olhar livre"));
				break;

			case 96: // Lock target
				Text = FText::FromString(TEXT("Fixar alvo"));
				break;

			}
			break;

		case 9: // SQ
			switch (TextIndex)
			{
			case 0: // APEX BARRAGE
				Text = FText::FromString(TEXT("APEX BARRAGE"));
				break;

			case 1: // Aim
				Text = FText::FromString(TEXT("Shënjestro"));
				break;

			case 2: // Apply
				Text = FText::FromString(TEXT("Zbato"));
				break;

			case 3: // Audio
				Text = FText::FromString(TEXT("Zëri"));
				break;

			case 4: // Back
				Text = FText::FromString(TEXT("Kthehu"));
				break;

			case 5: // Borderless (Desktop Resolution)
				Text = FText::FromString(TEXT("Pa kornizë (rezolucioni i desktopit)"));
				break;

			case 6: // Brake
				Text = FText::FromString(TEXT("Freno"));
				break;

			case 7: // CONTROLS:
				Text = FText::FromString(TEXT("KONTROLLET:"));
				break;

			case 8: // Click Apply to save volume settings.
				Text = FText::FromString(TEXT("Kliko Zbato për të ruajtur cilësimet e volumit."));
				break;

			case 9: // Click Apply to save your bindings.
				Text = FText::FromString(TEXT("Kliko Zbato për të ruajtur tastet e caktuara."));
				break;

			case 10: // Click Apply to save your changes.
				Text = FText::FromString(TEXT("Kliko Zbato për të ruajtur ndryshimet."));
				break;

			case 11: // Click Apply to save your language.
				Text = FText::FromString(TEXT("Kliko Zbato për të ruajtur gjuhën e zgjedhur."));
				break;

			case 12: // Click a binding, then press a key. Esc cancels. Defaults are on the right.
				Text = FText::FromString(TEXT("Kliko një tast të caktuar, pastaj shtyp një tast të ri. Esc anulon. Tastet e parazgjedhura janë djathtas."));
				break;

			case 13: // Confirm display changes within 15 seconds.
				Text = FText::FromString(TEXT("Konfirmo ndryshimet e ekranit brenda 15 sekondave."));
				break;

			case 14: // Controls
				Text = FText::FromString(TEXT("Kontrollet"));
				break;

			case 15: // Controls Help
				Text = FText::FromString(TEXT("Ndihmë për kontrollet"));
				break;

			case 16: // Could not open the main menu.
				Text = FText::FromString(TEXT("Nuk u hap menyja kryesore."));
				break;

			case 17: // Could not save settings.
				Text = FText::FromString(TEXT("Nuk u ruajtën cilësimet."));
				break;

			case 18: // Current: {0}
				Text = FText::FromString(TEXT("Aktualisht: {0}"));
				break;

			case 19: // Display
				Text = FText::FromString(TEXT("Ekrani"));
				break;

			case 20: // Effects Volume
				Text = FText::FromString(TEXT("Volumi i efekteve"));
				break;

			case 21: // Exit
				Text = FText::FromString(TEXT("Dil"));
				break;

			case 22: // FULL VICTORY
				Text = FText::FromString(TEXT("FITORE E PLOTË"));
				break;

			case 23: // Fire Cannon
				Text = FText::FromString(TEXT("Qëllo me top"));
				break;

			case 24: // Frame Rate Limit
				Text = FText::FromString(TEXT("Kufiri i kuadrove për sekondë"));
				break;

			case 25: // Free Look
				Text = FText::FromString(TEXT("Vështrim i lirë"));
				break;

			case 26: // Fullscreen
				Text = FText::FromString(TEXT("Ekran i plotë"));
				break;

			case 27: // Graphics Quality
				Text = FText::FromString(TEXT("Cilësia grafike"));
				break;

			case 28: // High
				Text = FText::FromString(TEXT("E lartë"));
				break;

			case 29: // Keep
				Text = FText::FromString(TEXT("Mbaj"));
				break;

			case 30: // Keep these display settings?
				Text = FText::FromString(TEXT("T'i mbash këto cilësime të ekranit?"));
				break;

			case 31: // Keep these display settings? Reverting in {0} seconds.
				Text = FText::FromString(TEXT("T'i mbash këto cilësime të ekranit? Rikthim pas {0} sekondash."));
				break;

			case 32: // Key {0} is already in use.
				Text = FText::FromString(TEXT("Tasti {0} është tashmë i caktuar."));
				break;

			case 33: // LMB
				Text = FText::FromString(TEXT("LMB"));
				break;

			case 34: // Language
				Text = FText::FromString(TEXT("Gjuha"));
				break;

			case 35: // Launch Missile
				Text = FText::FromString(TEXT("Lësho raketën"));
				break;

			case 36: // Loading...
				Text = FText::FromString(TEXT("Duke ngarkuar..."));
				break;

			case 37: // Lock Target
				Text = FText::FromString(TEXT("Kyç objektivin"));
				break;

			case 38: // Low
				Text = FText::FromString(TEXT("E ulët"));
				break;

			case 39: // MISSION FAILED
				Text = FText::FromString(TEXT("MISIONI DËSHTOI"));
				break;

			case 40: // MMB
				Text = FText::FromString(TEXT("MMB"));
				break;

			case 41: // Main Menu
				Text = FText::FromString(TEXT("Menyja kryesore"));
				break;

			case 42: // Main menu class is not assigned.
				Text = FText::FromString(TEXT("Klasa e menysë kryesore nuk është caktuar."));
				break;

			case 43: // Master Volume
				Text = FText::FromString(TEXT("Volumi kryesor"));
				break;

			case 44: // Medium
				Text = FText::FromString(TEXT("Mesatare"));
				break;

			case 45: // Move Backward
				Text = FText::FromString(TEXT("Lëviz prapa"));
				break;

			case 46: // Move Forward
				Text = FText::FromString(TEXT("Lëviz përpara"));
				break;

			case 47: // Music Volume
				Text = FText::FromString(TEXT("Volumi i muzikës"));
				break;

			case 48: // PARTIAL VICTORY
				Text = FText::FromString(TEXT("FITORE E PJESSHME"));
				break;

			case 49: // Pause
				Text = FText::FromString(TEXT("Pauzë"));
				break;

			case 50: // Play
				Text = FText::FromString(TEXT("Luaj"));
				break;

			case 51: // Please wait
				Text = FText::FromString(TEXT("Ju lutemi prisni"));
				break;

			case 52: // Press a key...
				Text = FText::FromString(TEXT("Shtyp një tast..."));
				break;

			case 53: // Previous display settings restored.
				Text = FText::FromString(TEXT("U rikthyen cilësimet e mëparshme të ekranit."));
				break;

			case 54: // Protect the allied convoy!
				Text = FText::FromString(TEXT("Mbro autokolonën aleate!"));
				break;

			case 55: // RETURN TO THE COMBAT AREA
				Text = FText::FromString(TEXT("KTHEHU NË ZONËN E LUFTIMIT"));
				break;

			case 56: // RMB
				Text = FText::FromString(TEXT("RMB"));
				break;

			case 57: // Reload
				Text = FText::FromString(TEXT("Rimbush"));
				break;

			case 58: // Reload at any supply post
				Text = FText::FromString(TEXT("Rimbush municionin në çdo pikë furnizimi"));
				break;

			case 59: // Reset Section
				Text = FText::FromString(TEXT("Rivendos seksionin"));
				break;

			case 60: // Resolution
				Text = FText::FromString(TEXT("Rezolucioni"));
				break;

			case 61: // Restart
				Text = FText::FromString(TEXT("Rifillo"));
				break;

			case 62: // Resume
				Text = FText::FromString(TEXT("Vazhdo"));
				break;

			case 63: // Return to  Post to Reload
				Text = FText::FromString(TEXT("Kthehu te pika e furnizimit për të rimbushur municionin"));
				break;

			case 64: // Revert
				Text = FText::FromString(TEXT("Rikthe"));
				break;

			case 65: // SETTINGS
				Text = FText::FromString(TEXT("CILËSIMET"));
				break;

			case 66: // Scope Zoom
				Text = FText::FromString(TEXT("Zmadhimi i shënjestrës"));
				break;

			case 67: // Section reset. Click Apply to save.
				Text = FText::FromString(TEXT("Seksioni u rivendos. Kliko Zbato për ta ruajtur."));
				break;

			case 68: // Select
				Text = FText::FromString(TEXT("Zgjidh"));
				break;

			case 69: // Settings
				Text = FText::FromString(TEXT("Cilësimet"));
				break;

			case 70: // TARGET DESTROYED
				Text = FText::FromString(TEXT("OBJEKTIVI U SHKATËRRUA"));
				break;

			case 71: // This key is reserved or unsupported.
				Text = FText::FromString(TEXT("Ky tast është i rezervuar ose nuk mbështetet."));
				break;

			case 72: // Turn Left
				Text = FText::FromString(TEXT("Kthehu majtas"));
				break;

			case 73: // Turn Right
				Text = FText::FromString(TEXT("Kthehu djathtas"));
				break;

			case 74: // Unlimited
				Text = FText::FromString(TEXT("Pa kufi"));
				break;

			case 75: // Vertical Sync
				Text = FText::FromString(TEXT("Sinkronizimi vertikal"));
				break;

			case 76: // Window Mode
				Text = FText::FromString(TEXT("Mënyra e dritares"));
				break;

			case 77: // Windowed
				Text = FText::FromString(TEXT("Në dritare"));
				break;

			case 78: // You betrayed your comrades
				Text = FText::FromString(TEXT("I tradhtove shokët e armëve"));
				break;

			case 79: // You betrayed your homeland
				Text = FText::FromString(TEXT("E tradhtove atdheun tënd"));
				break;

			case 80: // You failed to protect your allies.
				Text = FText::FromString(TEXT("Nuk arrite t'i mbrosh aleatët e tu."));
				break;

			case 81: // You failed to protect yourself and your allies.
				Text = FText::FromString(TEXT("Nuk arrite të mbrosh veten dhe aleatët e tu."));
				break;

			case 82: // You fled the battlefield! You are a deserter! Your actions cost your allies their lives!
				Text = FText::FromString(TEXT("U largove nga fusha e betejës! Je dezertor! Veprimet e tua u kushtuan jetën aleatëve të tu!\nAsnjë njësi aleate nuk i mbijetoi operacionit"));
				break;

			case 83: // You survived and escorted the remaining allied units to safety
				Text = FText::FromString(TEXT("Mbijetove dhe shoqërove njësitë aleate të mbetura drejt sigurisë"));
				break;

			case 84: // You survived and successfully protected all allied units
				Text = FText::FromString(TEXT("Mbijetove dhe mbrojte me sukses të gjitha njësitë aleate"));
				break;

			case 85: // H — Toggle Controls Help
				Text = FText::FromString(TEXT("H — Shfaq / fshih ndihmën për kontrollet\nLMB — Qëllo me topin kryesor\nSpace — Lësho raketën\nR — Aktivizo / çaktivizo rimbushjen e raketave\nF — Kyç / çkyç objektivin (pamja e shënjestrës)"));
				break;

			case 86: // Left Shift — Toggle Scope View
				Text = FText::FromString(TEXT("Left Shift — Aktivizo / çaktivizo pamjen e shënjestrës\nMbaj C — Vështrim i lirë (pamja e jashtme)\nZ — Ndrysho zmadhimin\nMbaj RMB — Zmadho (pamja e shënjestrës)"));
				break;

			case 87: // W — Move Forward
				Text = FText::FromString(TEXT("W — Lëviz përpara\nS — Freno / lëviz prapa\nA / D — Kthehu majtas / djathtas\nMausi — Shënjestro / shiko përreth"));
				break;

			case 88: // Scope zoom
				Text = FText::FromString(TEXT("Zmadhimi i shënjestrës"));
				break;

			case 89: // Fire cannon
				Text = FText::FromString(TEXT("Qëllo me top"));
				break;

			case 90: // Launch missile
				Text = FText::FromString(TEXT("Lësho raketën"));
				break;

			case 91: // Move forward
				Text = FText::FromString(TEXT("Lëviz përpara"));
				break;

			case 92: // Turn left
				Text = FText::FromString(TEXT("Kthehu majtas"));
				break;

			case 93: // Turn right
				Text = FText::FromString(TEXT("Kthehu djathtas"));
				break;

			case 94: // Switch camera / Zoom in
				Text = FText::FromString(TEXT("Ndrysho kamerën / Zmadho"));
				break;

			case 95: // Free look
				Text = FText::FromString(TEXT("Vështrim i lirë"));
				break;

			case 96: // Lock target
				Text = FText::FromString(TEXT("Kyç objektivin"));
				break;

			}
			break;

		case 10: // SK
			switch (TextIndex)
			{
			case 0: // APEX BARRAGE
				Text = FText::FromString(TEXT("APEX BARRAGE"));
				break;

			case 1: // Aim
				Text = FText::FromString(TEXT("Mierenie"));
				break;

			case 2: // Apply
				Text = FText::FromString(TEXT("Použiť"));
				break;

			case 3: // Audio
				Text = FText::FromString(TEXT("Zvuk"));
				break;

			case 4: // Back
				Text = FText::FromString(TEXT("Späť"));
				break;

			case 5: // Borderless (Desktop Resolution)
				Text = FText::FromString(TEXT("Bez okrajov (rozlíšenie pracovnej plochy)"));
				break;

			case 6: // Brake
				Text = FText::FromString(TEXT("Brzdenie"));
				break;

			case 7: // CONTROLS:
				Text = FText::FromString(TEXT("OVLÁDANIE:"));
				break;

			case 8: // Click Apply to save volume settings.
				Text = FText::FromString(TEXT("Kliknutím na Použiť uložíte nastavenia hlasitosti."));
				break;

			case 9: // Click Apply to save your bindings.
				Text = FText::FromString(TEXT("Kliknutím na Použiť uložíte priradenia klávesov."));
				break;

			case 10: // Click Apply to save your changes.
				Text = FText::FromString(TEXT("Kliknutím na Použiť uložíte zmeny."));
				break;

			case 11: // Click Apply to save your language.
				Text = FText::FromString(TEXT("Kliknutím na Použiť uložíte zvolený jazyk."));
				break;

			case 12: // Click a binding, then press a key. Esc cancels. Defaults are on the right.
				Text = FText::FromString(TEXT("Kliknite na priradený kláves a stlačte nový. Esc zruší zmenu. Predvolené klávesy sú vpravo."));
				break;

			case 13: // Confirm display changes within 15 seconds.
				Text = FText::FromString(TEXT("Potvrďte zmeny zobrazenia do 15 sekúnd."));
				break;

			case 14: // Controls
				Text = FText::FromString(TEXT("Ovládanie"));
				break;

			case 15: // Controls Help
				Text = FText::FromString(TEXT("Pomoc s ovládaním"));
				break;

			case 16: // Could not open the main menu.
				Text = FText::FromString(TEXT("Hlavné menu sa nepodarilo otvoriť."));
				break;

			case 17: // Could not save settings.
				Text = FText::FromString(TEXT("Nastavenia sa nepodarilo uložiť."));
				break;

			case 18: // Current: {0}
				Text = FText::FromString(TEXT("Aktuálne: {0}"));
				break;

			case 19: // Display
				Text = FText::FromString(TEXT("Zobrazenie"));
				break;

			case 20: // Effects Volume
				Text = FText::FromString(TEXT("Hlasitosť efektov"));
				break;

			case 21: // Exit
				Text = FText::FromString(TEXT("Ukončiť"));
				break;

			case 22: // FULL VICTORY
				Text = FText::FromString(TEXT("ÚPLNÉ VÍŤAZSTVO"));
				break;

			case 23: // Fire Cannon
				Text = FText::FromString(TEXT("Streľba z kanóna"));
				break;

			case 24: // Frame Rate Limit
				Text = FText::FromString(TEXT("Limit snímkovej frekvencie"));
				break;

			case 25: // Free Look
				Text = FText::FromString(TEXT("Voľný pohľad"));
				break;

			case 26: // Fullscreen
				Text = FText::FromString(TEXT("Celá obrazovka"));
				break;

			case 27: // Graphics Quality
				Text = FText::FromString(TEXT("Kvalita grafiky"));
				break;

			case 28: // High
				Text = FText::FromString(TEXT("Vysoká"));
				break;

			case 29: // Keep
				Text = FText::FromString(TEXT("Ponechať"));
				break;

			case 30: // Keep these display settings?
				Text = FText::FromString(TEXT("Ponechať tieto nastavenia zobrazenia?"));
				break;

			case 31: // Keep these display settings? Reverting in {0} seconds.
				Text = FText::FromString(TEXT("Ponechať tieto nastavenia zobrazenia? Obnovenie o {0} sekúnd."));
				break;

			case 32: // Key {0} is already in use.
				Text = FText::FromString(TEXT("Kláves {0} sa už používa."));
				break;

			case 33: // LMB
				Text = FText::FromString(TEXT("LMB"));
				break;

			case 34: // Language
				Text = FText::FromString(TEXT("Jazyk"));
				break;

			case 35: // Launch Missile
				Text = FText::FromString(TEXT("Odpálenie rakety"));
				break;

			case 36: // Loading...
				Text = FText::FromString(TEXT("Načítava sa..."));
				break;

			case 37: // Lock Target
				Text = FText::FromString(TEXT("Zamknutie cieľa"));
				break;

			case 38: // Low
				Text = FText::FromString(TEXT("Nízka"));
				break;

			case 39: // MISSION FAILED
				Text = FText::FromString(TEXT("MISIA ZLYHALA"));
				break;

			case 40: // MMB
				Text = FText::FromString(TEXT("MMB"));
				break;

			case 41: // Main Menu
				Text = FText::FromString(TEXT("Hlavné menu"));
				break;

			case 42: // Main menu class is not assigned.
				Text = FText::FromString(TEXT("Trieda hlavného menu nie je priradená."));
				break;

			case 43: // Master Volume
				Text = FText::FromString(TEXT("Celková hlasitosť"));
				break;

			case 44: // Medium
				Text = FText::FromString(TEXT("Stredná"));
				break;

			case 45: // Move Backward
				Text = FText::FromString(TEXT("Pohyb dozadu"));
				break;

			case 46: // Move Forward
				Text = FText::FromString(TEXT("Pohyb dopredu"));
				break;

			case 47: // Music Volume
				Text = FText::FromString(TEXT("Hlasitosť hudby"));
				break;

			case 48: // PARTIAL VICTORY
				Text = FText::FromString(TEXT("ČIASTOČNÉ VÍŤAZSTVO"));
				break;

			case 49: // Pause
				Text = FText::FromString(TEXT("Pauza"));
				break;

			case 50: // Play
				Text = FText::FromString(TEXT("Hrať"));
				break;

			case 51: // Please wait
				Text = FText::FromString(TEXT("Čakajte, prosím"));
				break;

			case 52: // Press a key...
				Text = FText::FromString(TEXT("Stlačte kláves..."));
				break;

			case 53: // Previous display settings restored.
				Text = FText::FromString(TEXT("Predchádzajúce nastavenia zobrazenia boli obnovené."));
				break;

			case 54: // Protect the allied convoy!
				Text = FText::FromString(TEXT("Ochráň spojenecký konvoj!"));
				break;

			case 55: // RETURN TO THE COMBAT AREA
				Text = FText::FromString(TEXT("VRÁŤ SA DO BOJOVEJ OBLASTI"));
				break;

			case 56: // RMB
				Text = FText::FromString(TEXT("RMB"));
				break;

			case 57: // Reload
				Text = FText::FromString(TEXT("Prebíjanie"));
				break;

			case 58: // Reload at any supply post
				Text = FText::FromString(TEXT("Doplň muníciu na ľubovoľnom zásobovacom stanovišti"));
				break;

			case 59: // Reset Section
				Text = FText::FromString(TEXT("Obnoviť sekciu"));
				break;

			case 60: // Resolution
				Text = FText::FromString(TEXT("Rozlíšenie"));
				break;

			case 61: // Restart
				Text = FText::FromString(TEXT("Reštartovať"));
				break;

			case 62: // Resume
				Text = FText::FromString(TEXT("Pokračovať"));
				break;

			case 63: // Return to  Post to Reload
				Text = FText::FromString(TEXT("Vráť sa na stanovište a doplň muníciu"));
				break;

			case 64: // Revert
				Text = FText::FromString(TEXT("Vrátiť zmeny"));
				break;

			case 65: // SETTINGS
				Text = FText::FromString(TEXT("NASTAVENIA"));
				break;

			case 66: // Scope Zoom
				Text = FText::FromString(TEXT("Priblíženie zameriavača"));
				break;

			case 67: // Section reset. Click Apply to save.
				Text = FText::FromString(TEXT("Sekcia bola obnovená. Kliknutím na Použiť uložíte zmeny."));
				break;

			case 68: // Select
				Text = FText::FromString(TEXT("Vybrať"));
				break;

			case 69: // Settings
				Text = FText::FromString(TEXT("Nastavenia"));
				break;

			case 70: // TARGET DESTROYED
				Text = FText::FromString(TEXT("CIEĽ ZNIČENÝ"));
				break;

			case 71: // This key is reserved or unsupported.
				Text = FText::FromString(TEXT("Tento kláves je vyhradený alebo nepodporovaný."));
				break;

			case 72: // Turn Left
				Text = FText::FromString(TEXT("Zatáčanie doľava"));
				break;

			case 73: // Turn Right
				Text = FText::FromString(TEXT("Zatáčanie doprava"));
				break;

			case 74: // Unlimited
				Text = FText::FromString(TEXT("Bez obmedzenia"));
				break;

			case 75: // Vertical Sync
				Text = FText::FromString(TEXT("Vertikálna synchronizácia"));
				break;

			case 76: // Window Mode
				Text = FText::FromString(TEXT("Režim okna"));
				break;

			case 77: // Windowed
				Text = FText::FromString(TEXT("V okne"));
				break;

			case 78: // You betrayed your comrades
				Text = FText::FromString(TEXT("Zradil si svojich spolubojovníkov"));
				break;

			case 79: // You betrayed your homeland
				Text = FText::FromString(TEXT("Zradil si svoju vlasť"));
				break;

			case 80: // You failed to protect your allies.
				Text = FText::FromString(TEXT("Nedokázal si ochrániť svojich spojencov."));
				break;

			case 81: // You failed to protect yourself and your allies.
				Text = FText::FromString(TEXT("Nedokázal si ochrániť seba ani svojich spojencov."));
				break;

			case 82: // You fled the battlefield! You are a deserter! Your actions cost your allies their lives!
				Text = FText::FromString(TEXT("Utiekol si z bojiska! Si dezertér! Tvoje činy stáli tvojich spojencov život!\nOperáciu neprežila žiadna spojenecká jednotka"));
				break;

			case 83: // You survived and escorted the remaining allied units to safety
				Text = FText::FromString(TEXT("Prežil si a odviedol zostávajúce spojenecké jednotky do bezpečia"));
				break;

			case 84: // You survived and successfully protected all allied units
				Text = FText::FromString(TEXT("Prežil si a úspešne ochránil všetky spojenecké jednotky"));
				break;

			case 85: // H — Toggle Controls Help
				Text = FText::FromString(TEXT("H — Zobraziť / skryť pomoc s ovládaním\nLMB — Streľba z hlavného kanóna\nSpace — Odpáliť raketu\nR — Zapnúť / vypnúť prebíjanie rakiet\nF — Zamknúť / odomknúť cieľ (pohľad cez zameriavač)"));
				break;

			case 86: // Left Shift — Toggle Scope View
				Text = FText::FromString(TEXT("Left Shift — Zapnúť / vypnúť pohľad cez zameriavač\nDržať C — Voľný pohľad (vonkajší pohľad)\nZ — Prepnúť priblíženie\nDržať RMB — Priblížiť (pohľad cez zameriavač)"));
				break;

			case 87: // W — Move Forward
				Text = FText::FromString(TEXT("W — Pohyb dopredu\nS — Brzdenie / cúvanie\nA / D — Zatáčanie doľava / doprava\nMyš — Mierenie / rozhliadanie"));
				break;

			case 88: // Scope zoom
				Text = FText::FromString(TEXT("Priblíženie zameriavača"));
				break;

			case 89: // Fire cannon
				Text = FText::FromString(TEXT("Streľba z kanóna"));
				break;

			case 90: // Launch missile
				Text = FText::FromString(TEXT("Odpálenie rakety"));
				break;

			case 91: // Move forward
				Text = FText::FromString(TEXT("Pohyb dopredu"));
				break;

			case 92: // Turn left
				Text = FText::FromString(TEXT("Zatáčanie doľava"));
				break;

			case 93: // Turn right
				Text = FText::FromString(TEXT("Zatáčanie doprava"));
				break;

			case 94: // Switch camera / Zoom in
				Text = FText::FromString(TEXT("Zmena kamery / Priblíženie"));
				break;

			case 95: // Free look
				Text = FText::FromString(TEXT("Voľný pohľad"));
				break;

			case 96: // Lock target
				Text = FText::FromString(TEXT("Zamknutie cieľa"));
				break;

			}
			break;

		case 11: // CS
			switch (TextIndex)
			{
			case 0: // APEX BARRAGE
				Text = FText::FromString(TEXT("APEX BARRAGE"));
				break;

			case 1: // Aim
				Text = FText::FromString(TEXT("Míření"));
				break;

			case 2: // Apply
				Text = FText::FromString(TEXT("Použít"));
				break;

			case 3: // Audio
				Text = FText::FromString(TEXT("Zvuk"));
				break;

			case 4: // Back
				Text = FText::FromString(TEXT("Zpět"));
				break;

			case 5: // Borderless (Desktop Resolution)
				Text = FText::FromString(TEXT("Bez okrajů (rozlišení plochy)"));
				break;

			case 6: // Brake
				Text = FText::FromString(TEXT("Brzdění"));
				break;

			case 7: // CONTROLS:
				Text = FText::FromString(TEXT("OVLÁDÁNÍ:"));
				break;

			case 8: // Click Apply to save volume settings.
				Text = FText::FromString(TEXT("Kliknutím na Použít uložíte nastavení hlasitosti."));
				break;

			case 9: // Click Apply to save your bindings.
				Text = FText::FromString(TEXT("Kliknutím na Použít uložíte přiřazení kláves."));
				break;

			case 10: // Click Apply to save your changes.
				Text = FText::FromString(TEXT("Kliknutím na Použít uložíte změny."));
				break;

			case 11: // Click Apply to save your language.
				Text = FText::FromString(TEXT("Kliknutím na Použít uložíte zvolený jazyk."));
				break;

			case 12: // Click a binding, then press a key. Esc cancels. Defaults are on the right.
				Text = FText::FromString(TEXT("Klikněte na přiřazenou klávesu a stiskněte novou. Esc zruší změnu. Výchozí klávesy jsou vpravo."));
				break;

			case 13: // Confirm display changes within 15 seconds.
				Text = FText::FromString(TEXT("Potvrďte změny zobrazení do 15 sekund."));
				break;

			case 14: // Controls
				Text = FText::FromString(TEXT("Ovládání"));
				break;

			case 15: // Controls Help
				Text = FText::FromString(TEXT("Nápověda k ovládání"));
				break;

			case 16: // Could not open the main menu.
				Text = FText::FromString(TEXT("Hlavní nabídku se nepodařilo otevřít."));
				break;

			case 17: // Could not save settings.
				Text = FText::FromString(TEXT("Nastavení se nepodařilo uložit."));
				break;

			case 18: // Current: {0}
				Text = FText::FromString(TEXT("Aktuálně: {0}"));
				break;

			case 19: // Display
				Text = FText::FromString(TEXT("Zobrazení"));
				break;

			case 20: // Effects Volume
				Text = FText::FromString(TEXT("Hlasitost efektů"));
				break;

			case 21: // Exit
				Text = FText::FromString(TEXT("Ukončit"));
				break;

			case 22: // FULL VICTORY
				Text = FText::FromString(TEXT("ÚPLNÉ VÍTĚZSTVÍ"));
				break;

			case 23: // Fire Cannon
				Text = FText::FromString(TEXT("Střelba z kanónu"));
				break;

			case 24: // Frame Rate Limit
				Text = FText::FromString(TEXT("Limit snímkové frekvence"));
				break;

			case 25: // Free Look
				Text = FText::FromString(TEXT("Volný pohled"));
				break;

			case 26: // Fullscreen
				Text = FText::FromString(TEXT("Celá obrazovka"));
				break;

			case 27: // Graphics Quality
				Text = FText::FromString(TEXT("Kvalita grafiky"));
				break;

			case 28: // High
				Text = FText::FromString(TEXT("Vysoká"));
				break;

			case 29: // Keep
				Text = FText::FromString(TEXT("Ponechat"));
				break;

			case 30: // Keep these display settings?
				Text = FText::FromString(TEXT("Ponechat tato nastavení zobrazení?"));
				break;

			case 31: // Keep these display settings? Reverting in {0} seconds.
				Text = FText::FromString(TEXT("Ponechat tato nastavení zobrazení? Obnovení za {0} sekund."));
				break;

			case 32: // Key {0} is already in use.
				Text = FText::FromString(TEXT("Klávesa {0} se již používá."));
				break;

			case 33: // LMB
				Text = FText::FromString(TEXT("LMB"));
				break;

			case 34: // Language
				Text = FText::FromString(TEXT("Jazyk"));
				break;

			case 35: // Launch Missile
				Text = FText::FromString(TEXT("Odpálení rakety"));
				break;

			case 36: // Loading...
				Text = FText::FromString(TEXT("Načítání..."));
				break;

			case 37: // Lock Target
				Text = FText::FromString(TEXT("Zamknutí cíle"));
				break;

			case 38: // Low
				Text = FText::FromString(TEXT("Nízká"));
				break;

			case 39: // MISSION FAILED
				Text = FText::FromString(TEXT("MISE SELHALA"));
				break;

			case 40: // MMB
				Text = FText::FromString(TEXT("MMB"));
				break;

			case 41: // Main Menu
				Text = FText::FromString(TEXT("Hlavní nabídka"));
				break;

			case 42: // Main menu class is not assigned.
				Text = FText::FromString(TEXT("Třída hlavní nabídky není přiřazena."));
				break;

			case 43: // Master Volume
				Text = FText::FromString(TEXT("Celková hlasitost"));
				break;

			case 44: // Medium
				Text = FText::FromString(TEXT("Střední"));
				break;

			case 45: // Move Backward
				Text = FText::FromString(TEXT("Pohyb dozadu"));
				break;

			case 46: // Move Forward
				Text = FText::FromString(TEXT("Pohyb vpřed"));
				break;

			case 47: // Music Volume
				Text = FText::FromString(TEXT("Hlasitost hudby"));
				break;

			case 48: // PARTIAL VICTORY
				Text = FText::FromString(TEXT("ČÁSTEČNÉ VÍTĚZSTVÍ"));
				break;

			case 49: // Pause
				Text = FText::FromString(TEXT("Pauza"));
				break;

			case 50: // Play
				Text = FText::FromString(TEXT("Hrát"));
				break;

			case 51: // Please wait
				Text = FText::FromString(TEXT("Čekejte prosím"));
				break;

			case 52: // Press a key...
				Text = FText::FromString(TEXT("Stiskněte klávesu..."));
				break;

			case 53: // Previous display settings restored.
				Text = FText::FromString(TEXT("Předchozí nastavení zobrazení byla obnovena."));
				break;

			case 54: // Protect the allied convoy!
				Text = FText::FromString(TEXT("Ochraň spojenecký konvoj!"));
				break;

			case 55: // RETURN TO THE COMBAT AREA
				Text = FText::FromString(TEXT("VRAŤ SE DO BOJOVÉ OBLASTI"));
				break;

			case 56: // RMB
				Text = FText::FromString(TEXT("RMB"));
				break;

			case 57: // Reload
				Text = FText::FromString(TEXT("Přebíjení"));
				break;

			case 58: // Reload at any supply post
				Text = FText::FromString(TEXT("Doplň munici na libovolném zásobovacím stanovišti"));
				break;

			case 59: // Reset Section
				Text = FText::FromString(TEXT("Obnovit sekci"));
				break;

			case 60: // Resolution
				Text = FText::FromString(TEXT("Rozlišení"));
				break;

			case 61: // Restart
				Text = FText::FromString(TEXT("Restartovat"));
				break;

			case 62: // Resume
				Text = FText::FromString(TEXT("Pokračovat"));
				break;

			case 63: // Return to  Post to Reload
				Text = FText::FromString(TEXT("Vrať se na stanoviště a doplň munici"));
				break;

			case 64: // Revert
				Text = FText::FromString(TEXT("Vrátit změny"));
				break;

			case 65: // SETTINGS
				Text = FText::FromString(TEXT("NASTAVENÍ"));
				break;

			case 66: // Scope Zoom
				Text = FText::FromString(TEXT("Přiblížení zaměřovače"));
				break;

			case 67: // Section reset. Click Apply to save.
				Text = FText::FromString(TEXT("Sekce byla obnovena. Kliknutím na Použít uložíte změny."));
				break;

			case 68: // Select
				Text = FText::FromString(TEXT("Vybrat"));
				break;

			case 69: // Settings
				Text = FText::FromString(TEXT("Nastavení"));
				break;

			case 70: // TARGET DESTROYED
				Text = FText::FromString(TEXT("CÍL ZNIČEN"));
				break;

			case 71: // This key is reserved or unsupported.
				Text = FText::FromString(TEXT("Tato klávesa je vyhrazena nebo není podporována."));
				break;

			case 72: // Turn Left
				Text = FText::FromString(TEXT("Zatáčení doleva"));
				break;

			case 73: // Turn Right
				Text = FText::FromString(TEXT("Zatáčení doprava"));
				break;

			case 74: // Unlimited
				Text = FText::FromString(TEXT("Bez omezení"));
				break;

			case 75: // Vertical Sync
				Text = FText::FromString(TEXT("Vertikální synchronizace"));
				break;

			case 76: // Window Mode
				Text = FText::FromString(TEXT("Režim okna"));
				break;

			case 77: // Windowed
				Text = FText::FromString(TEXT("V okně"));
				break;

			case 78: // You betrayed your comrades
				Text = FText::FromString(TEXT("Zradil jsi své spolubojovníky"));
				break;

			case 79: // You betrayed your homeland
				Text = FText::FromString(TEXT("Zradil jsi svou vlast"));
				break;

			case 80: // You failed to protect your allies.
				Text = FText::FromString(TEXT("Nedokázal jsi ochránit své spojence."));
				break;

			case 81: // You failed to protect yourself and your allies.
				Text = FText::FromString(TEXT("Nedokázal jsi ochránit sebe ani své spojence."));
				break;

			case 82: // You fled the battlefield! You are a deserter! Your actions cost your allies their lives!
				Text = FText::FromString(TEXT("Utekl jsi z bojiště! Jsi dezertér! Tvé činy stály tvé spojence život!\nOperaci nepřežila žádná spojenecká jednotka"));
				break;

			case 83: // You survived and escorted the remaining allied units to safety
				Text = FText::FromString(TEXT("Přežil jsi a doprovodil zbývající spojenecké jednotky do bezpečí"));
				break;

			case 84: // You survived and successfully protected all allied units
				Text = FText::FromString(TEXT("Přežil jsi a úspěšně ochránil všechny spojenecké jednotky"));
				break;

			case 85: // H — Toggle Controls Help
				Text = FText::FromString(TEXT("H — Zobrazit / skrýt nápovědu k ovládání\nLMB — Střelba z hlavního kanónu\nSpace — Odpálit raketu\nR — Zapnout / vypnout přebíjení raket\nF — Zamknout / odemknout cíl (pohled přes zaměřovač)"));
				break;

			case 86: // Left Shift — Toggle Scope View
				Text = FText::FromString(TEXT("Left Shift — Zapnout / vypnout pohled přes zaměřovač\nDržet C — Volný pohled (vnější pohled)\nZ — Přepnout přiblížení\nDržet RMB — Přiblížit (pohled přes zaměřovač)"));
				break;

			case 87: // W — Move Forward
				Text = FText::FromString(TEXT("W — Pohyb vpřed\nS — Brzdění / couvání\nA / D — Zatáčení doleva / doprava\nMyš — Míření / rozhlížení"));
				break;

			case 88: // Scope zoom
				Text = FText::FromString(TEXT("Přiblížení zaměřovače"));
				break;

			case 89: // Fire cannon
				Text = FText::FromString(TEXT("Střelba z kanónu"));
				break;

			case 90: // Launch missile
				Text = FText::FromString(TEXT("Odpálení rakety"));
				break;

			case 91: // Move forward
				Text = FText::FromString(TEXT("Pohyb vpřed"));
				break;

			case 92: // Turn left
				Text = FText::FromString(TEXT("Zatáčení doleva"));
				break;

			case 93: // Turn right
				Text = FText::FromString(TEXT("Zatáčení doprava"));
				break;

			case 94: // Switch camera / Zoom in
				Text = FText::FromString(TEXT("Změna kamery / Přiblížení"));
				break;

			case 95: // Free look
				Text = FText::FromString(TEXT("Volný pohled"));
				break;

			case 96: // Lock target
				Text = FText::FromString(TEXT("Zamknutí cíle"));
				break;

			}
			break;

		case 12: // HU
			switch (TextIndex)
			{
			case 0: // APEX BARRAGE
				Text = FText::FromString(TEXT("APEX BARRAGE"));
				break;

			case 1: // Aim
				Text = FText::FromString(TEXT("Célzás"));
				break;

			case 2: // Apply
				Text = FText::FromString(TEXT("Alkalmaz"));
				break;

			case 3: // Audio
				Text = FText::FromString(TEXT("Hang"));
				break;

			case 4: // Back
				Text = FText::FromString(TEXT("Vissza"));
				break;

			case 5: // Borderless (Desktop Resolution)
				Text = FText::FromString(TEXT("Szegély nélküli (az asztal felbontása)"));
				break;

			case 6: // Brake
				Text = FText::FromString(TEXT("Fékezés"));
				break;

			case 7: // CONTROLS:
				Text = FText::FromString(TEXT("IRÁNYÍTÁS:"));
				break;

			case 8: // Click Apply to save volume settings.
				Text = FText::FromString(TEXT("A hangerő-beállítások mentéséhez kattints az Alkalmaz gombra."));
				break;

			case 9: // Click Apply to save your bindings.
				Text = FText::FromString(TEXT("A billentyűkiosztás mentéséhez kattints az Alkalmaz gombra."));
				break;

			case 10: // Click Apply to save your changes.
				Text = FText::FromString(TEXT("A módosítások mentéséhez kattints az Alkalmaz gombra."));
				break;

			case 11: // Click Apply to save your language.
				Text = FText::FromString(TEXT("A kiválasztott nyelv mentéséhez kattints az Alkalmaz gombra."));
				break;

			case 12: // Click a binding, then press a key. Esc cancels. Defaults are on the right.
				Text = FText::FromString(TEXT("Kattints egy hozzárendelt billentyűre, majd nyomj meg egy újat. Az Esc megszakítja a műveletet. Az alapértelmezett billentyűk jobb oldalon láthatók."));
				break;

			case 13: // Confirm display changes within 15 seconds.
				Text = FText::FromString(TEXT("15 másodpercen belül erősítsd meg a megjelenítési módosításokat."));
				break;

			case 14: // Controls
				Text = FText::FromString(TEXT("Irányítás"));
				break;

			case 15: // Controls Help
				Text = FText::FromString(TEXT("Irányítási súgó"));
				break;

			case 16: // Could not open the main menu.
				Text = FText::FromString(TEXT("Nem sikerült megnyitni a főmenüt."));
				break;

			case 17: // Could not save settings.
				Text = FText::FromString(TEXT("Nem sikerült menteni a beállításokat."));
				break;

			case 18: // Current: {0}
				Text = FText::FromString(TEXT("Jelenlegi: {0}"));
				break;

			case 19: // Display
				Text = FText::FromString(TEXT("Megjelenítés"));
				break;

			case 20: // Effects Volume
				Text = FText::FromString(TEXT("Effektek hangereje"));
				break;

			case 21: // Exit
				Text = FText::FromString(TEXT("Kilépés"));
				break;

			case 22: // FULL VICTORY
				Text = FText::FromString(TEXT("TELJES GYŐZELEM"));
				break;

			case 23: // Fire Cannon
				Text = FText::FromString(TEXT("Ágyútűz"));
				break;

			case 24: // Frame Rate Limit
				Text = FText::FromString(TEXT("Képkockasebesség korlátja"));
				break;

			case 25: // Free Look
				Text = FText::FromString(TEXT("Szabad nézet"));
				break;

			case 26: // Fullscreen
				Text = FText::FromString(TEXT("Teljes képernyő"));
				break;

			case 27: // Graphics Quality
				Text = FText::FromString(TEXT("Grafikai minőség"));
				break;

			case 28: // High
				Text = FText::FromString(TEXT("Magas"));
				break;

			case 29: // Keep
				Text = FText::FromString(TEXT("Megtartás"));
				break;

			case 30: // Keep these display settings?
				Text = FText::FromString(TEXT("Megtartod ezeket a megjelenítési beállításokat?"));
				break;

			case 31: // Keep these display settings? Reverting in {0} seconds.
				Text = FText::FromString(TEXT("Megtartod ezeket a megjelenítési beállításokat? Visszaállítás {0} másodperc múlva."));
				break;

			case 32: // Key {0} is already in use.
				Text = FText::FromString(TEXT("A(z) {0} billentyű már használatban van."));
				break;

			case 33: // LMB
				Text = FText::FromString(TEXT("LMB"));
				break;

			case 34: // Language
				Text = FText::FromString(TEXT("Nyelv"));
				break;

			case 35: // Launch Missile
				Text = FText::FromString(TEXT("Rakétaindítás"));
				break;

			case 36: // Loading...
				Text = FText::FromString(TEXT("Betöltés..."));
				break;

			case 37: // Lock Target
				Text = FText::FromString(TEXT("Célpont befogása"));
				break;

			case 38: // Low
				Text = FText::FromString(TEXT("Alacsony"));
				break;

			case 39: // MISSION FAILED
				Text = FText::FromString(TEXT("SIKERTELEN KÜLDETÉS"));
				break;

			case 40: // MMB
				Text = FText::FromString(TEXT("MMB"));
				break;

			case 41: // Main Menu
				Text = FText::FromString(TEXT("Főmenü"));
				break;

			case 42: // Main menu class is not assigned.
				Text = FText::FromString(TEXT("A főmenü osztálya nincs hozzárendelve."));
				break;

			case 43: // Master Volume
				Text = FText::FromString(TEXT("Fő hangerő"));
				break;

			case 44: // Medium
				Text = FText::FromString(TEXT("Közepes"));
				break;

			case 45: // Move Backward
				Text = FText::FromString(TEXT("Hátramenet"));
				break;

			case 46: // Move Forward
				Text = FText::FromString(TEXT("Előremenet"));
				break;

			case 47: // Music Volume
				Text = FText::FromString(TEXT("Zene hangereje"));
				break;

			case 48: // PARTIAL VICTORY
				Text = FText::FromString(TEXT("RÉSZLEGES GYŐZELEM"));
				break;

			case 49: // Pause
				Text = FText::FromString(TEXT("Szünet"));
				break;

			case 50: // Play
				Text = FText::FromString(TEXT("Játék indítása"));
				break;

			case 51: // Please wait
				Text = FText::FromString(TEXT("Kérlek, várj"));
				break;

			case 52: // Press a key...
				Text = FText::FromString(TEXT("Nyomj meg egy billentyűt..."));
				break;

			case 53: // Previous display settings restored.
				Text = FText::FromString(TEXT("A korábbi megjelenítési beállítások visszaállítva."));
				break;

			case 54: // Protect the allied convoy!
				Text = FText::FromString(TEXT("Védd meg a szövetséges konvojt!"));
				break;

			case 55: // RETURN TO THE COMBAT AREA
				Text = FText::FromString(TEXT("TÉRJ VISSZA A HARCTÉRRE"));
				break;

			case 56: // RMB
				Text = FText::FromString(TEXT("RMB"));
				break;

			case 57: // Reload
				Text = FText::FromString(TEXT("Újratöltés"));
				break;

			case 58: // Reload at any supply post
				Text = FText::FromString(TEXT("Töltsd fel a lőszert bármelyik utánpótlási ponton"));
				break;

			case 59: // Reset Section
				Text = FText::FromString(TEXT("Szakasz visszaállítása"));
				break;

			case 60: // Resolution
				Text = FText::FromString(TEXT("Felbontás"));
				break;

			case 61: // Restart
				Text = FText::FromString(TEXT("Újraindítás"));
				break;

			case 62: // Resume
				Text = FText::FromString(TEXT("Folytatás"));
				break;

			case 63: // Return to  Post to Reload
				Text = FText::FromString(TEXT("Térj vissza az utánpótlási pontra a lőszer feltöltéséhez"));
				break;

			case 64: // Revert
				Text = FText::FromString(TEXT("Visszaállítás"));
				break;

			case 65: // SETTINGS
				Text = FText::FromString(TEXT("BEÁLLÍTÁSOK"));
				break;

			case 66: // Scope Zoom
				Text = FText::FromString(TEXT("Irányzék nagyítása"));
				break;

			case 67: // Section reset. Click Apply to save.
				Text = FText::FromString(TEXT("A szakasz visszaállítva. A mentéshez kattints az Alkalmaz gombra."));
				break;

			case 68: // Select
				Text = FText::FromString(TEXT("Kiválasztás"));
				break;

			case 69: // Settings
				Text = FText::FromString(TEXT("Beállítások"));
				break;

			case 70: // TARGET DESTROYED
				Text = FText::FromString(TEXT("CÉLPONT MEGSEMMISÍTVE"));
				break;

			case 71: // This key is reserved or unsupported.
				Text = FText::FromString(TEXT("Ez a billentyű fenntartott vagy nem támogatott."));
				break;

			case 72: // Turn Left
				Text = FText::FromString(TEXT("Balra fordulás"));
				break;

			case 73: // Turn Right
				Text = FText::FromString(TEXT("Jobbra fordulás"));
				break;

			case 74: // Unlimited
				Text = FText::FromString(TEXT("Korlátlan"));
				break;

			case 75: // Vertical Sync
				Text = FText::FromString(TEXT("Függőleges szinkronizálás"));
				break;

			case 76: // Window Mode
				Text = FText::FromString(TEXT("Ablakmód"));
				break;

			case 77: // Windowed
				Text = FText::FromString(TEXT("Ablakos"));
				break;

			case 78: // You betrayed your comrades
				Text = FText::FromString(TEXT("Elárultad a bajtársaidat"));
				break;

			case 79: // You betrayed your homeland
				Text = FText::FromString(TEXT("Elárultad a hazádat"));
				break;

			case 80: // You failed to protect your allies.
				Text = FText::FromString(TEXT("Nem sikerült megvédened a szövetségeseidet."));
				break;

			case 81: // You failed to protect yourself and your allies.
				Text = FText::FromString(TEXT("Nem sikerült megvédened magadat és a szövetségeseidet."));
				break;

			case 82: // You fled the battlefield! You are a deserter! Your actions cost your allies their lives!
				Text = FText::FromString(TEXT("Elmenekültél a csatatérről! Dezertőr vagy! Tetteid a szövetségeseid életébe kerültek!\nEgyetlen szövetséges egység sem élte túl a hadműveletet"));
				break;

			case 83: // You survived and escorted the remaining allied units to safety
				Text = FText::FromString(TEXT("Túlélted a bevetést, és biztonságba kísérted a megmaradt szövetséges egységeket"));
				break;

			case 84: // You survived and successfully protected all allied units
				Text = FText::FromString(TEXT("Túlélted a bevetést, és sikeresen megvédted az összes szövetséges egységet"));
				break;

			case 85: // H — Toggle Controls Help
				Text = FText::FromString(TEXT("H — Irányítási súgó megjelenítése / elrejtése\nLMB — Főfegyver elsütése\nSpace — Rakétaindítás\nR — Rakéta-újratöltés be- / kikapcsolása\nF — Célpont befogása / elengedése (irányzéknézet)"));
				break;

			case 86: // Left Shift — Toggle Scope View
				Text = FText::FromString(TEXT("Left Shift — Irányzéknézet be- / kikapcsolása\nC nyomva tartása — Szabad nézet (külső nézet)\nZ — Nagyítás váltása\nRMB nyomva tartása — Nagyítás (irányzéknézet)"));
				break;

			case 87: // W — Move Forward
				Text = FText::FromString(TEXT("W — Előremenet\nS — Fékezés / hátramenet\nA / D — Balra / jobbra fordulás\nEgér — Célzás / körülnézés"));
				break;

			case 88: // Scope zoom
				Text = FText::FromString(TEXT("Irányzék nagyítása"));
				break;

			case 89: // Fire cannon
				Text = FText::FromString(TEXT("Ágyútűz"));
				break;

			case 90: // Launch missile
				Text = FText::FromString(TEXT("Rakétaindítás"));
				break;

			case 91: // Move forward
				Text = FText::FromString(TEXT("Előremenet"));
				break;

			case 92: // Turn left
				Text = FText::FromString(TEXT("Balra fordulás"));
				break;

			case 93: // Turn right
				Text = FText::FromString(TEXT("Jobbra fordulás"));
				break;

			case 94: // Switch camera / Zoom in
				Text = FText::FromString(TEXT("Kameraváltás / Nagyítás"));
				break;

			case 95: // Free look
				Text = FText::FromString(TEXT("Szabad nézet"));
				break;

			case 96: // Lock target
				Text = FText::FromString(TEXT("Célpont befogása"));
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
			Result.Reserve(GameTextCount * 12);

			// Prefer exact English sources before matching an existing translation.
			for (int32 Index = 0; Index < GameTextCount; ++Index)
				Result.Emplace(ManualGameText(Index, 1).ToString(), Index);

			for (int32 Index = 0; Index < GameTextCount; ++Index)
				for (int32 Language = 2; Language <= 12; ++Language)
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
    return LanguageCodes()[FMath::Clamp(LanguageNum - 1, 0, 11)];
}


const TArray<FName>& UGameTranslationsFunctionLibrary::LanguageCodes()
{
    static const TArray<FName> Codes = {TEXT("EN"), TEXT("RU"), TEXT("FR"), TEXT("LV"), TEXT("ZH"), TEXT("ES"), 
		TEXT("BS"), TEXT("PT"), TEXT("SQ"), TEXT("SK"), TEXT("CS"), TEXT("HU")};
    return Codes;
}


const TArray<FString>& UGameTranslationsFunctionLibrary::LanguageNames()
{
    static const TArray<FString> Names = {TEXT("English"), TEXT("Русский"), TEXT("Français"), TEXT("Latviešu"), TEXT("简体中文"), 
		TEXT("Español"), TEXT("Bosanski"), TEXT("Português") , TEXT("Shqip"), TEXT("Slovenčina") , TEXT("Čeština") , TEXT("Magyar")};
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
