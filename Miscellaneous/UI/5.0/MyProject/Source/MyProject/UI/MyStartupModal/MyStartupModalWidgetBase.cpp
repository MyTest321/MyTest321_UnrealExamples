#include "MyStartupModalWidgetBase.h"
#include "../../MyPlayerController.h"

void UMyStartupModalWidgetBase::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	bShow_ShopModeSelect_Widget	= false;
	bShow_Cancel_Widget			= false;

	if (auto* Ch = GetMyCharacter())
	{
		if (Ch->GetVelocity().Length() > 100)
			bShow_WASD_Widget = false; // hide after first character move

		TickMyShopMode();
	}

	auto ShowWidget = [](UWidget* W, bool bShow)
	{
		if (!W)
			return;
		auto Value = bShow ? ESlateVisibility::Visible : ESlateVisibility::Collapsed;
		if (Value == W->GetVisibility())
			return;
		W->SetVisibility(Value);
	};

	#define OP(Widget) do { ShowWidget(UI_##Widget, bShow_##Widget); } while(false)
	//----
		OP(WASD_Widget			);
		OP(Cancel_Widget		);
		OP(ShopModeSelect_Widget);
	#undef OP
}

void UMyStartupModalWidgetBase::TickMyShopMode()
{
	if (auto* PC = GetMyPlayerController())
	{
		switch (PC->GetCurEMyShopMode())
		{
			case EMyShopMode::Normal:
			{
				if (PC->IsVisibility_Visualized_UI_MyOfferShopWidget())
				{
					bShow_WASD_Widget = false;

					bShow_ShopModeSelect_Widget	= false;
					bShow_Cancel_Widget			= false;
				}
			} break;
			case EMyShopMode::UX:
			{
				if (PC->IsVisibility_Visualized_UI_UX_MyOfferShopWidgetImpl())
				{
					bShow_WASD_Widget = false;
					
					bShow_ShopModeSelect_Widget	= false;
					bShow_Cancel_Widget			= false;
				}
			} break;
			default:
			{
				bShow_ShopModeSelect_Widget	= true;
				bShow_Cancel_Widget			= true;
			} break;
		}
	}
}