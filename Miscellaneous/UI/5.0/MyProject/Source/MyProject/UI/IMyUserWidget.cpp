#include "IMyUserWidget.h"
#include "Blueprint/UserWidget.h"
#include "Components/ListView.h"

UMyUserWidget::UMyUserWidget(const FObjectInitializer& Initializer)
	: Super(Initializer) { }

void IMyUserWidget::SafeAddToViewport(int ZOrder /*= 0*/)
{
	if (auto* ThisObj = GetThis()) {
		if (!ThisObj->IsInViewport())
		{
			ThisObj->AddToViewport(ZOrder);
		}
	}
}

void IMyUserWidget::SafeRemoveFromParent()
{
	if (auto* ThisObj = GetThis()) {
		if (ThisObj->IsInViewport())
		{
			ThisObj->RemoveFromParent();
		}
	}
}

void IMyUserWidget::SetActive(bool bVisible)
{
	if (auto* ThisObj = GetThis()) {
		ThisObj->SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}

void IMyUserWidget::SwitchVisualize()
{
	if (auto* ThisObj = GetThis())
	{
		bool bActive = IsVisibility_Visualized();
		SetActive(!bActive);
	}
}

bool IMyUserWidget::IsVisibility_Visualized()
{
	if (auto* ThisObj = GetThis()) {
		ESlateVisibility e = ThisObj->GetVisibility();
		return e != ESlateVisibility::Collapsed && e != ESlateVisibility::Hidden; 
	}
	return false;
}

void IMyUserWidget::Execute_OnSetHidden()
{
	if (auto* ThisObj = GetThis()) {
		ThisObj->SetVisibility(ESlateVisibility::Hidden);
	}
}

void IMyUserWidget::Execute_OnSetCollapsed()
{
	if (auto* ThisObj = GetThis()) {
		ThisObj->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void IMyUserWidget::Execute_OnSetHitTestInvisible()
{
	if (auto* ThisObj = GetThis()) {
		ThisObj->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
}

void IMyUserWidget::Execute_OnSetSelfHitTestInvisible()
{
	if (auto* ThisObj = GetThis()) {
		ThisObj->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	}
}
