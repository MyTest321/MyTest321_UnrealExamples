#pragma once

#include "../MyViewWidgetBase.h"
#include "MyStartupModalWidgetBase.generated.h"

UCLASS(ClassGroup = UI, Abstract)
class UMyStartupModalWidgetBase : public UMyViewWidgetBase
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, Transient, meta=(BindWidget))
	TObjectPtr<UWidget> UI_WASD_Widget;

	UPROPERTY(VisibleAnywhere, Transient, meta=(BindWidget))
	TObjectPtr<UWidget> UI_Cancel_Widget;
	UPROPERTY(VisibleAnywhere, Transient, meta=(BindWidget))
	TObjectPtr<UWidget> UI_ShopModeSelect_Widget;

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
private:
	void TickMyShopMode();

	bool bShow_WASD_Widget				= true;
	bool bShow_Cancel_Widget			= false;
	bool bShow_ShopModeSelect_Widget	= false;
};