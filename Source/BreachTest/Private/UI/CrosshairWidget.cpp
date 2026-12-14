// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.


#include "UI/CrosshairWidget.h"
#include "UI/CrosshairDataAsset.h"
#include "Components/Image.h"
#include "Components/CanvasPanelSlot.h"

void UCrosshairWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UpdateCrosshair();
}

void UCrosshairWidget::InitializeCrosshair(UCrosshairDataAsset* DataAsset)
{
	CrosshairDataAsset = DataAsset;
	UpdateCrosshair();
}

void UCrosshairWidget::SetTargetingType(ETargetingType NewType)
{
	if (CurrentTargetingType == NewType)
	{
		return;
	}

	CurrentTargetingType = NewType;
	UpdateCrosshair();
}

void UCrosshairWidget::UpdateCrosshair()
{
	if (!CrosshairImage || !CrosshairDataAsset)
	{
		return;
	}

	const FCrosshairStyle& Style = CrosshairDataAsset->GetStyle(CurrentTargetingType);

	if (Style.Texture)
	{
		CrosshairImage->SetBrushFromTexture(Style.Texture);
	}

	CrosshairImage->SetColorAndOpacity(Style.Color);

	if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(CrosshairImage->Slot))
	{
		CanvasSlot->SetSize(Style.Size);
	}
}