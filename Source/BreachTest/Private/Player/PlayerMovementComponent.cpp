// Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.


#include "Player/PlayerMovementComponent.h"

#include "Character/CharacterMovementDataAsset.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/PlayerCharacter.h"

UPlayerMovementComponent::UPlayerMovementComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UPlayerMovementComponent::BeginPlay()
{
	Super::BeginPlay();

	PlayerCharacter = Cast<APlayerCharacter>(GetOwner());

	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Error, TEXT("PlayerMovementComponent requires APlayerCharacter."));
		return;
	}

	PlayerCharacter->OnPlayerInputAction.AddUObject(this, &UPlayerMovementComponent::HandlePlayerInput);
}

void UPlayerMovementComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (PlayerCharacter)
	{
		PlayerCharacter->OnPlayerInputAction.RemoveAll(this);
	}
	
	Super::EndPlay(EndPlayReason);
}

void UPlayerMovementComponent::Move(const FVector2D& Value)
{
	if (!PlayerCharacter || !PlayerCharacter->Controller)
	{
		return;
	}

	const FRotator ControlRotation = PlayerCharacter->Controller->GetControlRotation();

	const FRotator YawRotation(0.0f, ControlRotation.Yaw, 0.0f);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

	const FVector RightDirection =FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	PlayerCharacter->AddMovementInput(ForwardDirection, Value.Y);
	PlayerCharacter->AddMovementInput(RightDirection, Value.X);
}

void UPlayerMovementComponent::Look(const FVector2D& Value)
{
	if (!PlayerCharacter || !PlayerCharacter->Controller)
	{
		return;
	}

	PlayerCharacter->AddControllerYawInput(Value.X);
	PlayerCharacter->AddControllerPitchInput(Value.Y);
}

void UPlayerMovementComponent::Jump(bool bPressed)
{
	if (!PlayerCharacter)
	{
		return;
	}
	
	UCharacterMovementComponent* Movement = PlayerCharacter->GetCharacterMovement();

	if (bPressed)
	{
		PlayerCharacter->Jump();
	}
	else
	{
		PlayerCharacter->StopJumping();
		
		if (Movement && Movement->Velocity.Z > 0.0f)
		{
			Movement->Velocity.Z = 0.0f;
		}
	}
}

void UPlayerMovementComponent::Crouch(bool bPressed)
{
	if (!PlayerCharacter)
	{
		return;
	}

	if (bPressed)
	{
		PlayerCharacter->Crouch();
	}
	else
	{
		PlayerCharacter->UnCrouch();
	}
}

void UPlayerMovementComponent::Sprint(bool bPressed)
{
	if (!PlayerCharacter)
	{
		return;
	}

	const UCharacterMovementDataAsset* Data = PlayerCharacter->GetMovementData();
	if (!Data)
	{
		return;
	}

	if (UCharacterMovementComponent* Movement = PlayerCharacter->GetCharacterMovement())
	{
		Movement->MaxWalkSpeed = bPressed ? Data->SprintSpeed : Data->WalkSpeed;
	}
}

void UPlayerMovementComponent::HandlePlayerInput(EPlayerInputAction Action, ETriggerEvent TriggerEvent, const FInputActionValue& Value)
{
	switch (Action)
	{
	case EPlayerInputAction::Move:
		Move(Value.Get<FVector2D>());
		break;

	case EPlayerInputAction::Look:
		Look(Value.Get<FVector2D>());
		break;

	case EPlayerInputAction::Jump:
		{
			if (TriggerEvent == ETriggerEvent::Started)
			{
				Jump(true);
			}
			else if (TriggerEvent == ETriggerEvent::Completed || TriggerEvent == ETriggerEvent::Canceled)
			{
				Jump(false);
			}
			break;
		}
	
	case EPlayerInputAction::Crouch:
		{
			if (TriggerEvent == ETriggerEvent::Started)
			{
				Crouch(true);
			}
			else if (TriggerEvent == ETriggerEvent::Completed || TriggerEvent == ETriggerEvent::Canceled)
			{
				Crouch(false);
			}

			break;
		}
	
	case EPlayerInputAction::Sprint:
		{
			if (TriggerEvent == ETriggerEvent::Started)
			{
				Sprint(true);
			}
			else if (TriggerEvent == ETriggerEvent::Canceled || TriggerEvent == ETriggerEvent::Completed)
			{
				Sprint(false);
			}
			
			break;
		}
	default:
		break;
	}
}

