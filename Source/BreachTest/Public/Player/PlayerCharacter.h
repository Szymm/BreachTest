// Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Character/BaseCharacter.h"
#include "Input/PlayerInputConfig.h"
#include "PlayerCharacter.generated.h"

class UCharacterMovementDataAsset;
class UInputMappingContext;
class UHealthComponent;
class UPlayerMovementComponent;
class UPlayerInputDataAsset;
class USpringArmComponent;
class UCameraComponent;

DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnPlayerInputAction, EPlayerInputAction, ETriggerEvent, const FInputActionValue&);

UCLASS()
class BREACHTEST_API APlayerCharacter : public ABaseCharacter
{
	GENERATED_BODY()

public:
	APlayerCharacter();
	
	virtual void PawnClientRestart() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	void AddInputMappingContext(UInputMappingContext* MappingContext, int32 Priority);
	
	void DebugNetworkRole() const;
	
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
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<UHealthComponent> HealthComponent;
	
	
	void HandleInputAction(const FInputActionInstance& Instance);
};
