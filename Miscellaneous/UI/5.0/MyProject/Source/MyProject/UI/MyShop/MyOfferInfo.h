#pragma once

#include "CoreMinimal.h"
#include "MyOfferShopProduct.h"
#include "MyOfferInfo.generated.h"

UCLASS(BlueprintType)
class UMyOfferInfo : public UObject
{
	GENERATED_BODY()
public:
	UFUNCTION(Category = "MyShop|UMyOfferInfo", BlueprintCallable)
	FText GetName() const { return Info.Name;}
	UFUNCTION(Category = "MyShop|UMyOfferInfo", BlueprintCallable)
	UMyOfferInfo* SetName(FText NewName) { Info.Name = NewName; return this; }

	UFUNCTION(Category = "MyShop|UMyOfferInfo", BlueprintCallable)
	FText GetDescription() const { return Info.Description; }
	UFUNCTION(Category = "MyShop|UMyOfferInfo", BlueprintCallable)
	UMyOfferInfo* SetDescription(FText NewDescription) { Info.Description = NewDescription; return this; }

	UFUNCTION(Category = "MyShop|UMyOfferInfo", BlueprintCallable)
	EMyOfferType GetOfferType() const { return Info.OfferType; }
	UFUNCTION(Category = "MyShop|UMyOfferInfo", BlueprintCallable)
	UMyOfferInfo* SetOfferType(EMyOfferType NewOfferType) { Info.OfferType = NewOfferType; return this; }

	UFUNCTION(Category = "MyShop|UMyOfferInfo", BlueprintCallable)
	TSoftObjectPtr<UTexture2D> GetSoftIconTexture() const { return Info.Icon; }
	UFUNCTION(Category = "MyShop|UMyOfferInfo", BlueprintCallable)
	UMyOfferInfo* SetIcon(TSoftObjectPtr<UTexture2D> NewIcon) { Info.Icon = NewIcon; return this; }

	UFUNCTION(Category = "MyShop|UMyOfferInfo", BlueprintCallable)
	int32 GetPrice() const { return Info.Price; }
	UFUNCTION(Category = "MyShop|UMyOfferInfo", BlueprintCallable)
	FText GetFormattedPrice() const { return FText::AsNumber(Info.Price); }
	UFUNCTION(Category = "MyShop|UMyOfferInfo", BlueprintCallable)
	UMyOfferInfo* SetPrice(int32 NewPrice) { Info.Price = NewPrice; return this; }

	UFUNCTION(Category = "MyShop|UMyOfferInfo", BlueprintCallable)
	EItemQuality GetItemQuality() const { return Info.ItemQuality; }
	UFUNCTION(Category = "MyShop|UMyOfferInfo", BlueprintCallable)
	UMyOfferInfo* SetItemQuality(EItemQuality NewItemQuality) { Info.ItemQuality = NewItemQuality; return this; }

	void InitFromRow(const FMyOfferShopProduct& Row) {
		Info = Row;
	}

private:
	UPROPERTY(Category = "MyShop|UMyOfferInfo", VisibleAnywhere, meta = (AllowPrivateAccess = "true"))
	FMyOfferShopProduct Info;
};
