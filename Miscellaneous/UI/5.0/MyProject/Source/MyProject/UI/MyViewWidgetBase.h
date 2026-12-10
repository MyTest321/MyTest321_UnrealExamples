#pragma once

#include "Blueprint/UserWidget.h"
#include "IMyUserWidget.h"
#include "MyViewWidgetBase.generated.h"

class AMyPlayerController;
class AMyCharacter;

UCLASS(Abstract)
class UMyViewWidgetBase : public UUserWidget, public IMyUserWidget
{
	GENERATED_BODY()
public:
	AMyPlayerController*	GetMyPlayerController();
	AMyCharacter*			GetMyCharacter();
private:
	// Disable Super functions
	void AddToViewport(int ZOrder = 0) { Super::AddToViewport(); }
	void RemoveFromParent() { Super::RemoveFromParent(); }
};
