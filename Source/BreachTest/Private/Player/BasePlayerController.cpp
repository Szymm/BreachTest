// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.


#include "Player/BasePlayerController.h"
#include "Components/TargetingComponent.h"
#include "UI/CrosshairWidget.h"


ABasePlayerController::ABasePlayerController()
{
	TargetingComponent = CreateDefaultSubobject<UTargetingComponent>(TEXT("TargetingComponent"));
}

void ABasePlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController())
	{
		return;
	}

	if (CrosshairWidgetClass)
	{
		CrosshairWidget = CreateWidget<UCrosshairWidget>(this, CrosshairWidgetClass);

		if (CrosshairWidget)
		{
			CrosshairWidget->InitializeCrosshair(CrosshairDataAsset);
			CrosshairWidget->AddToViewport();
		}
	}

	if (TargetingComponent)
	{
		TargetingComponent->OnTargetingChanged.AddDynamic(this, &ABasePlayerController::HandleTargetingChanged);
	}
}

void ABasePlayerController::HandleTargetingChanged(const FTargetingResult& Result)
{
	if (CrosshairWidget)
	{
		CrosshairWidget->SetTargetingType(Result.Type);
	}
}