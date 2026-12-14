// Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Game/TargetingTypes.h"
#include "CrosshairWidget.generated.h"

class UImage;
class UCrosshairDataAsset;

UCLASS()
class BREACHTEST_API UCrosshairWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void InitializeCrosshair(UCrosshairDataAsset* DataAsset);

	void SetTargetingType(ETargetingType NewType);

protected:
	virtual void NativeConstruct() override;

private:
	void UpdateCrosshair();

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> CrosshairImage;

	UPROPERTY()
	TObjectPtr<UCrosshairDataAsset> CrosshairDataAsset;

	ETargetingType CurrentTargetingType = ETargetingType::None;
};