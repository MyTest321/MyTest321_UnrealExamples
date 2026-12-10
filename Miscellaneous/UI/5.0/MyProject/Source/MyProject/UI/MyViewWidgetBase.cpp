#include "MyViewWidgetBase.h"
#include "../MyPlayerController.h"

AMyPlayerController* UMyViewWidgetBase::GetMyPlayerController()
{
	return GetOwningPlayer<AMyPlayerController>();
}

AMyCharacter* UMyViewWidgetBase::GetMyCharacter()
{
	auto* PC = GetMyPlayerController();
	return PC ? PC->GetMyCharacter() : nullptr;
}
