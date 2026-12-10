#pragma once

#include "MyCharacter.h"
#include "GameFramework/PlayerController.h"
#include "MyPlayerController.generated.h"

struct FInputActionValue;

UENUM()
enum class EMyShopMode : uint8
{
	None,
	Normal,
	UX
};

UCLASS(Abstract)
class AMyPlayerController : public APlayerController
{
	GENERATED_BODY()

	UPROPERTY(Category = Input, EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputMappingContext> InputMappingContext;

	UPROPERTY(Category = Input, EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> IA_Move;

	UPROPERTY(Category = Input, EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> IA_Look;

	UPROPERTY(Category = Input, EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> IA_Jump;

	UPROPERTY(Category = Input, EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> IA_Cancel;
	
	UPROPERTY(Category = Input, EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> IA_ShopToggle;
	
	UPROPERTY(Category = Input, EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> IA_ShopToggle_Normal;
	UPROPERTY(Category = Input, EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> IA_ShopToggle_UX;
	
	UPROPERTY(Category = UI, VisibleAnywhere)
	TSubclassOf<class UMyStartupModalWidgetBase> UI_MyStartupModalWidgetClass;
	UPROPERTY(Category = UI, Transient, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UMyStartupModalWidgetBase> UI_MyStartupModalWidget;
	
	UPROPERTY(Category = UI, VisibleAnywhere)
	TSubclassOf<class UMyOfferShopWidgetBase> UI_MyOfferShopWidgetClass;
	UPROPERTY(Category = UI, Transient, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UMyOfferShopWidgetBase> UI_MyOfferShopWidget;
	
	UPROPERTY(Category = UI, VisibleAnywhere)
	TSubclassOf<class UMyOfferShopWidgetBase> UX_MyOfferShopWidgetClass;
	UPROPERTY(Category = UI, Transient, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UMyOfferShopWidgetBase> UX_MyOfferShopWidgetImpl;
	
	UPROPERTY(Transient, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	EMyShopMode CurEMyShopMode = EMyShopMode::None;
	
	void HideAllShopWidgets();
	void SetActive_UI_MyOfferShopWidget(bool isActive);
	void SetActive_UI_UX_MyOfferShopWidgetImpl(bool isActive);
	
public:
	AMyPlayerController();

	AMyCharacter* GetMyCharacter() const;
	
	bool IsVisibility_Visualized_UI_MyOfferShopWidget();
	bool IsVisibility_Visualized_UI_UX_MyOfferShopWidgetImpl();
	
	EMyShopMode GetCurEMyShopMode() { return CurEMyShopMode; }

protected:
	virtual void SetupInputComponent() override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void IA_Move_Triggered	  (const FInputActionValue& Value);
	void IA_Look_Triggered	  (const FInputActionValue& Value);
	void IA_Jump_Started	  (const FInputActionValue& Value);
	void IA_Jump_Completed	  (const FInputActionValue& Value);

	void IA_Cancel_Started	  (const FInputActionValue& Value);
	void IA_ShopToggle_Started(const FInputActionValue& Value);
	void IA_ShopToggle_Normal_Started(const FInputActionValue& Value);
	void IA_ShopToggle_UX_Started(const FInputActionValue& Value);
};