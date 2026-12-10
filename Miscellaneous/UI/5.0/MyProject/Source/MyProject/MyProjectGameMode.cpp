// Copyright Epic Games, Inc. All Rights Reserved.

#include "MyProjectGameMode.h"
#include "UObject/ConstructorHelpers.h"

AMyProjectGameMode::AMyProjectGameMode()
{
	MY_CDO_FINDER(DefaultPawnClass,			TEXT("/Game/ThirdPerson/Blueprints/BP_MyCharacter"));
	MY_CDO_FINDER(PlayerControllerClass,	TEXT("/Game/ThirdPerson/Blueprints/BP_MyPlayerController"));
}
