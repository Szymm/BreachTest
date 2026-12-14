// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BasePlayerController.generated.h"

class UCrosshairWidget;
class UCrosshairDataAsset;
class UTargetingComponent;

UCLASS()
class BREACHTEST_API ABasePlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ABasePlayerController();

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandleTargetingChanged(const FTargetingResult& Result);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Targeting", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UTargetingComponent> TargetingComponent;

	UPROPERTY(EditDefaultsOnly, Category="UI")
	TSubclassOf<UCrosshairWidget> CrosshairWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category="UI")
	TObjectPtr<UCrosshairDataAsset> CrosshairDataAsset;

	UPROPERTY()
	TObjectPtr<UCrosshairWidget> CrosshairWidget;
};
