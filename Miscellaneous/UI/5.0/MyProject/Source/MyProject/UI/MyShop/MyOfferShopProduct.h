#pragma once

#include "CoreMinimal.h"
#include "MyOfferShopProduct.generated.h"

UENUM(BlueprintType)
enum class EMyOfferType : uint8
{
	Normal,
	Featured
};

UENUM(BlueprintType)
enum class EItemQuality : uint8
{
	Green   UMETA(DisplayName = "Green (Common)"),
	Blue    UMETA(DisplayName = "Blue (Rare)"),
	Purple  UMETA(DisplayName = "Purple (Epic)"),
	Orange  UMETA(DisplayName = "Orange (Legendary)"),
//	Red     UMETA(DisplayName = "Red (Mythic)", ToolTip = "This is the highest quality item available."), no use atm
	__END   UMETA(Hidden)
};

USTRUCT()
struct FMyOfferShopProduct : public FTableRowBase {
	GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MyShop|FMyOfferShopProduct")
    FName ID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MyShop|FMyOfferShopProduct")
	EMyOfferType OfferType = EMyOfferType::Normal;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MyShop|FMyOfferShopProduct")
	EItemQuality ItemQuality = EItemQuality::Green;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MyShop|FMyOfferShopProduct")
    FText Name;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MyShop|FMyOfferShopProduct")
    FText Description;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MyShop|FMyOfferShopProduct")
    int32 Price;

    // Use TSoftObjectPtr to avoid loading all icons at once
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MyShop|FMyOfferShopProduct")
    TSoftObjectPtr<UTexture2D> Icon;
};