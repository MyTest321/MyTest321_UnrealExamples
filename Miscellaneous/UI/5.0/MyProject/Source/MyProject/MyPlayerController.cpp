#include "MyPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"

#include "MyOfferShopWidgetBase.h"
#include "MyStartupModalWidgetBase.h"

AMyPlayerController::AMyPlayerController()
{
	MY_CDO_FINDER(InputMappingContext,			TEXT("/Game/ThirdPerson/Input/IMC_Default"));
	MY_CDO_FINDER(IA_Move,						TEXT("/Game/ThirdPerson/Input/Actions/IA_Move"));
	MY_CDO_FINDER(IA_Look,						TEXT("/Game/ThirdPerson/Input/Actions/IA_Look"));
	MY_CDO_FINDER(IA_Jump,						TEXT("/Game/ThirdPerson/Input/Actions/IA_Jump"));

	MY_CDO_FINDER(IA_Cancel,					TEXT("/Game/ThirdPerson/Input/Actions/IA_Cancel"));
	MY_CDO_FINDER(IA_ShopToggle,				TEXT("/Game/ThirdPerson/Input/Actions/IA_ShopToggle"));
	MY_CDO_FINDER(IA_ShopToggle_Normal,			TEXT("/Game/ThirdPerson/Input/Actions/IA_ShopToggle_Normal"));
	MY_CDO_FINDER(IA_ShopToggle_UX,				TEXT("/Game/ThirdPerson/Input/Actions/IA_ShopToggle_UX"));

	MY_CDO_FINDER(UI_MyStartupModalWidgetClass,	TEXT("/Game/ThirdPerson/UI/MyStartup/Panels/WBP_MyStartupModalWidget"));
	MY_CDO_FINDER(UI_MyOfferShopWidgetClass,	TEXT("/Game/ThirdPerson/UI/MyShop/Panels/WBP_MyOfferShopWidget"));
	MY_CDO_FINDER(UX_MyOfferShopWidgetClass,	TEXT("/Game/ThirdPerson/UI/MyShop/Panels/UX_MyOfferShopWidgetImpl"));
}

AMyCharacter* AMyPlayerController::GetMyCharacter() const
{
	return CastChecked<AMyCharacter>(Super::GetCharacter());
}

void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	auto* InputComp = CastChecked<UEnhancedInputComponent>(InputComponent);
	if (!InputComp)
	{
		MY_LOG_ERROR(TEXT("PlayerController missing UEnhancedInputComponent"));
		return;
	}

	if (auto* InputSys = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		InputSys->AddMappingContext(InputMappingContext, 0);
	}

	auto BindAction = [&](const TCHAR* ActionName
			, UInputAction* Action
			, ETriggerEvent Event
			, void (ThisClass::*Func)(const FInputActionValue& Value))
	{
		if (!Action)
			MY_LOG_ERROR(TEXT("InputAction {} is null"), ActionName);
		else
			InputComp->BindAction(Action, Event, this, Func);
	};

	#define MY_BIND_INPUT_ACTION(Action, Event) \
		BindAction(TEXT(#Action), Action, ETriggerEvent::Event, &ThisClass::Action##_##Event); \
	//---
		MY_BIND_INPUT_ACTION(IA_Move,				Triggered);
		MY_BIND_INPUT_ACTION(IA_Look,				Triggered);
		MY_BIND_INPUT_ACTION(IA_Jump,				Started);
		MY_BIND_INPUT_ACTION(IA_Jump,				Completed);
		MY_BIND_INPUT_ACTION(IA_Cancel,				Started);
		MY_BIND_INPUT_ACTION(IA_ShopToggle,			Started);
		MY_BIND_INPUT_ACTION(IA_ShopToggle_Normal,	Started);
		MY_BIND_INPUT_ACTION(IA_ShopToggle_UX,		Started);
	#undef MY_BIND_INPUT_ACTION
}

void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();

	SetShowMouseCursor(true);

	if (UI_MyStartupModalWidgetClass) { UI_MyStartupModalWidget = MyUI::CreateWidget(this, UI_MyStartupModalWidgetClass); }
	if (UI_MyOfferShopWidgetClass)    { UI_MyOfferShopWidget = MyUI::CreateWidget(this, UI_MyOfferShopWidgetClass); }
	if (UX_MyOfferShopWidgetClass)    { UX_MyOfferShopWidgetImpl = MyUI::CreateWidget(this, UX_MyOfferShopWidgetClass); }
	
	HideAllShopWidgets();
}

void AMyPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void AMyPlayerController::IA_Move_Triggered(const FInputActionValue& Value)
{
	auto* Ch = GetCharacter();
	if (!Ch) return;

	FVector2D MovementVector = Value.Get<FVector2D>();

	// find out which way is forward
	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);

	const FVector ForwardDirection	= FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection	= FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	// add movement 
	Ch->AddMovementInput(ForwardDirection, MovementVector.Y);
	Ch->AddMovementInput(RightDirection,   MovementVector.X);
}

void AMyPlayerController::IA_Look_Triggered(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	AddYawInput(  LookAxisVector.X);
	AddPitchInput(LookAxisVector.Y);
}

void AMyPlayerController::IA_Jump_Started(const FInputActionValue& Value)
{
	if (auto* Ch = GetMyCharacter()) { Ch->Jump(); }
}

void AMyPlayerController::IA_Jump_Completed(const FInputActionValue& Value)
{
	if (auto* Ch = GetMyCharacter()) { Ch->StopJumping(); }
}

void AMyPlayerController::IA_Cancel_Started(const FInputActionValue& Value)
{
	HideAllShopWidgets();
}

void AMyPlayerController::IA_ShopToggle_Started(const FInputActionValue& Value)
{
	if (CurEMyShopMode == EMyShopMode::None)
	{
		CurEMyShopMode = EMyShopMode::UX;
	}

	bool bActive1 = IsVisibility_Visualized_UI_MyOfferShopWidget();
	bool bActive2 = IsVisibility_Visualized_UI_UX_MyOfferShopWidgetImpl();
	
	if (bActive1 == true)
	{
		if (bActive2 == true)
		{
			HideAllShopWidgets();
			return;
		}
		SetActive_UI_MyOfferShopWidget(!bActive1);
		return;
	}
	if (bActive2 == true)
	{
		SetActive_UI_UX_MyOfferShopWidgetImpl(!bActive2);
		return;
	}

	if (CurEMyShopMode == EMyShopMode::UX)
	{
		SetActive_UI_UX_MyOfferShopWidgetImpl(!bActive1);
	}
	else if (CurEMyShopMode == EMyShopMode::Normal)
	{
		SetActive_UI_MyOfferShopWidget(!bActive2);
	}
}

void AMyPlayerController::IA_ShopToggle_Normal_Started(const FInputActionValue& Value)
{
	MY_LOG_INFO(TEXT("Normal Version"));
	CurEMyShopMode = EMyShopMode::Normal;
	HideAllShopWidgets();
	if (UI_MyOfferShopWidget) { UI_MyOfferShopWidget->SwitchVisualize(); }
}

void AMyPlayerController::IA_ShopToggle_UX_Started(const FInputActionValue& Value)
{
	MY_LOG_INFO(TEXT("UX Version"));
	CurEMyShopMode = EMyShopMode::UX;
	HideAllShopWidgets();
	if (UX_MyOfferShopWidgetImpl) { UX_MyOfferShopWidgetImpl->SwitchVisualize(); }
}

void AMyPlayerController::HideAllShopWidgets()
{
	SetActive_UI_MyOfferShopWidget(false);
	SetActive_UI_UX_MyOfferShopWidgetImpl(false);
}

void AMyPlayerController::SetActive_UI_MyOfferShopWidget(bool isActive)
{
	if (UI_MyOfferShopWidget) { UI_MyOfferShopWidget->SetActive(isActive); }
}
void AMyPlayerController::SetActive_UI_UX_MyOfferShopWidgetImpl(bool isActive)
{
	if (UX_MyOfferShopWidgetImpl) { UX_MyOfferShopWidgetImpl->SetActive(isActive); }
}

bool AMyPlayerController::IsVisibility_Visualized_UI_MyOfferShopWidget()
{
	if (UI_MyOfferShopWidget) { return UI_MyOfferShopWidget->IsVisibility_Visualized(); }
	return false;
}

bool AMyPlayerController::IsVisibility_Visualized_UI_UX_MyOfferShopWidgetImpl()
{
	if (UX_MyOfferShopWidgetImpl) { return UX_MyOfferShopWidgetImpl->IsVisibility_Visualized(); }
	return false;
}
