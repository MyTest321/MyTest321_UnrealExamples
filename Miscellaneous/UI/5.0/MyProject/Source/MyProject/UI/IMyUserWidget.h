#pragma once

#include "UObject/Interface.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "IMyUserWidget.generated.h"

class UUserWidget;

UINTERFACE()
class UMyUserWidget : public UInterface
{
	GENERATED_UINTERFACE_BODY()
};

class IMyUserWidget : public IInterface
{
	GENERATED_IINTERFACE_BODY()
public:
	void SafeAddToViewport(int ZOrder = 0);
	void SafeRemoveFromParent();
	
	void SetActive(bool bVisible);
	void SwitchVisualize();
	bool IsVisibility_Visualized();
	
#if 0
#pragma mark ================= Visibility ====================
#endif
	void Execute_OnSetHidden();
	void Execute_OnSetCollapsed();
	void Execute_OnSetHitTestInvisible();
	void Execute_OnSetSelfHitTestInvisible();
	
private:
	inline UUserWidget* GetThis() { return Cast<UUserWidget>((this)); }
};