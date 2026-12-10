#pragma once

#include "CoreMinimal.h"
#include "MyOfferWidgetBase.generated.h"

class UMyOfferInfo;

UCLASS(ClassGroup = UI, Abstract, Blueprintable, BlueprintType)
class UMyOfferWidgetBase : public UUserWidget
{
	GENERATED_BODY()
public:
	// This is the function you have to call after Creating a new instance of one of these widgets
	// With this pattern you can call SetupOffer again if you want to show something different
	// without creating a whole new widget, generally important for performance especially when working with
	// inventories and such where you'll most likely want to pool/reuse widgets to keep the UI fast
	UFUNCTION(Category = "MyShop|UMyOfferWidgetBase", BlueprintCallable)
	void SetupOffer(UMyOfferInfo* InOfferData)
	{
		// Threw in a little implementation here to explain why I don't tend to use BluprintNativeEvents
		// The primary reason is that it introduces possible user error where the call the parent function
		// in the wrong place or not at all.
		// The UX surrounding BlueprintImplementableEvent is also a little simpler.
		OfferData = InOfferData;
		OnOfferSet();
	}

	// We tell the Blueprint we got data to show
	// The Blueprint will most likely call GetOfferInfo() then the GetName, GetDescription, 
	// and many more to populate it's text fields, textures and everything else
	UFUNCTION(Category = "MyShop|UMyOfferWidgetBase", BlueprintImplementableEvent)
	void OnOfferSet();

	// Utility functions for the Blueprint to get data it will use 
	UFUNCTION(Category = "MyShop|UMyOfferWidgetBase", BlueprintCallable)
	UMyOfferInfo* GetOfferInfo() const { return OfferData; }
private:
	UPROPERTY(transient, VisibleAnywhere, meta = (AllowPrivateAccess = "true"))
	UMyOfferInfo* OfferData = nullptr;
};
