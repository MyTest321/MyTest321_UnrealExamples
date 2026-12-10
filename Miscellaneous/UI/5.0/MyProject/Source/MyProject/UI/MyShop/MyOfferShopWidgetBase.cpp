#include "MyOfferShopWidgetBase.h"
#include "MyOfferShopProduct.h"
#include "MyOfferInfo.h"

FDateTime UMyOfferShopWidgetBase::GetStoreRefreshDate() const
{
	return FDateTime::UtcNow();
}

#if WITH_EDITOR
void UMyOfferShopWidgetBase::ReadFromDTTable()
{
	if (!ShopProductTableJustForTest)
		return;

	CurrentOffers.Empty();
	TArray<FName> RowNames = ShopProductTableJustForTest->GetRowNames();
	for (const FName& RowName : RowNames)
	{
		const FMyOfferShopProduct* Row = ShopProductTableJustForTest->FindRow<FMyOfferShopProduct>(
			RowName
			, TEXT("ShopPreview")
			, true
		);
		if (!Row) continue;

		UMyOfferInfo* Offer = NewObject<UMyOfferInfo>(this);
		Offer->InitFromRow(*Row);
		CurrentOffers.Add(Offer);
	}	
}

void UMyOfferShopWidgetBase::DispatchGenerateOffers()
{
	if (CurrentOffers.IsEmpty())
		return;

	for (const auto& Offer : CurrentOffers) {
		GenerateOffer(Offer);
	}
	
	OnOfferGenerationCompleted();
}
#endif
