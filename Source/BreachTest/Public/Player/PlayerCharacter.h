// Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Input/PlayerInputConfig.h"
#include "PlayerCharacter.generated.h"

class UPlayerMovementComponent;
class UPlayerInputDataAsset;
class USpringArmComponent;
class UCameraComponent;

DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnPlayerInputAction, EPlayerInputAction, ETriggerEvent, const FInputActionValue&);

UCLASS()
class BREACHTEST_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APlayerCharacter();
	
	virtual void PawnClientRestart() override;
	
	FOnPlayerInputAction OnPlayerInputAction;

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UPlayerInputDataAsset> InputData;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UPlayerMovementComponent> MovementComponent;
	
	void HandleInputAction(const FInputActionInstance& Instance);

public:

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
