#pragma once

#include "../MyViewWidgetBase.h"
#include "MyOfferShopWidgetBase.generated.h"

class UMyOfferInfo;

UCLASS(ClassGroup = UI, Abstract, Blueprintable, BlueprintType)
class UMyOfferShopWidgetBase : public UMyViewWidgetBase
{
	GENERATED_BODY()
public:
	// This function tells the users that we have started reading offers
	// The Blueprint will most likely put up a throbber and text explaining were downloading data
	UFUNCTION(Category = "MyShop|UMyOfferShopWidgetBase", BlueprintImplementableEvent)
	void OnStartReadingOffers();

	// We tell the Blueprint we want to generate some UI for a specific Offer
	// Most likely the Blueprint will create an Offer widget and hand it the UOfferInfo* for it to do it's thing
	// I suggest API like this to allow the Blueprint full control over the layout
	// Maybe the visual design calls for a vertical box, and next week changes to scroll horizontally, 
	// or maybe a tile grid, or some combination.... you get the idea ;)
	UFUNCTION(Category = "MyShop|UMyOfferShopWidgetBase", BlueprintImplementableEvent)
	void GenerateOffer(UMyOfferInfo* OfferData);
	
	// This function tells the users that we have finished generating offers
	// The Blueprint will most likely hide the throbber and complete any setup of the screen
	UFUNCTION(Category = "MyShop|UMyOfferShopWidgetBase", BlueprintImplementableEvent)
	void OnOfferGenerationCompleted();

	// Utility functions for the Blueprint to get data it will use 
	UFUNCTION(Category = "MyShop|UMyOfferShopWidgetBase", BlueprintCallable)
	FDateTime GetStoreRefreshDate() const;
	
protected:
	// Keep all your internal function at least protected

#if WITH_EDITORONLY_DATA
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MyShop|UMyOfferShopWidgetBase")
	TObjectPtr<UDataTable> ShopProductTableJustForTest;
	
	UFUNCTION(BlueprintCallable, Category = "MyShop|UMyOfferShopWidgetBase") void ReadFromDTTable();
	UFUNCTION(BlueprintCallable, Category = "MyShop|UMyOfferShopWidgetBase") void DispatchGenerateOffers();
#endif
	
private:
	// More internal functions

	// All your data including UProperties!

	UPROPERTY(transient, VisibleAnywhere, Category = "MyShop|UMyOfferShopWidgetBase", meta = (AllowPrivateAccess = "true"))   
	TArray<UMyOfferInfo*> CurrentOffers;
};
