// Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#include "Character/BaseCharacter.h"
#include "Character/CharacterMovementDataAsset.h"
#include "GameFramework/CharacterMovementComponent.h"


ABaseCharacter::ABaseCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	
	bReplicates = true;
	ACharacter::SetReplicateMovement(true);
}

const UCharacterMovementDataAsset* ABaseCharacter::GetMovementData() const
{
	return MovementData;
}

void ABaseCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	ApplyMovementConfiguration();
}

void ABaseCharacter::ApplyMovementConfiguration() const
{
	if (!MovementData)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s has no MovementData assigned."), *GetName());
		return;
	}

	UCharacterMovementComponent* Movement = GetCharacterMovement();

	Movement->MaxWalkSpeed = MovementData->WalkSpeed;
	Movement->MaxWalkSpeedCrouched = MovementData->CrouchSpeed;
	Movement->JumpZVelocity = MovementData->JumpVelocity;
	Movement->AirControl = MovementData->AirControl;
	Movement->RotationRate = FRotator(0.0f, MovementData->RotationRate, 0.0f);
	Movement->GravityScale = MovementData->GravityScale;
	Movement->MaxAcceleration = MovementData->Acceleration;
	Movement->BrakingDecelerationWalking = MovementData->BrakingDecelerationWalking;
	Movement->GroundFriction = MovementData->GroundFriction;
	Movement->GetNavAgentPropertiesRef().bCanCrouch = true;
	Movement->bOrientRotationToMovement = MovementData->bOrientRotationToMovement;
	Movement->CrouchedHalfHeight = MovementData->CrouchedHalfHeight;
}
