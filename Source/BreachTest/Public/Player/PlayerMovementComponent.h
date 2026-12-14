// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Input/PlayerInputConfig.h"
#include "InputTriggers.h"
#include "InputActionValue.h"
#include "PlayerMovementComponent.generated.h"


struct FInputActionValue;
class APlayerCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BREACHTEST_API UPlayerMovementComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UPlayerMovementComponent();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY()
	TObjectPtr<APlayerCharacter> PlayerCharacter;

	void Move(const FVector2D& Value);
	void Look(const FVector2D& Value);
	void Jump(bool bPressed);
	void Crouch(bool bPressed);
	void Sprint(bool bPressed);
	
	void HandlePlayerInput(EPlayerInputAction Action, ETriggerEvent TriggerEvent, const FInputActionValue& Value);
};
