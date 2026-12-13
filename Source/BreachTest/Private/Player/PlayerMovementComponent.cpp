// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.


#include "Player/PlayerMovementComponent.h"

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

	default:
		break;
	}
}

