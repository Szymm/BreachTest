// Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#include "Player/PlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "Input/PlayerInputDataAsset.h"
#include "InputActionValue.h"
#include "Player/PlayerMovementComponent.h"

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	
	CameraBoom->SetupAttachment(RootComponent);

	CameraBoom->TargetArmLength = 300.0f;
	CameraBoom->bUsePawnControlRotation = true;
	
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom);
	FollowCamera->bUsePawnControlRotation = false;
	
	GetCharacterMovement()->MaxWalkSpeed = 450.0f;
	GetCharacterMovement()->JumpZVelocity = 500.0f;
	GetCharacterMovement()->AirControl = 0.35f;

	MovementComponent = CreateDefaultSubobject<UPlayerMovementComponent>(TEXT("MovementComponent"));
	
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
}

void APlayerCharacter::PawnClientRestart()
{
	Super::PawnClientRestart();

	APlayerController* PlayerController = Cast<APlayerController>(GetController());

	if (!PlayerController || !InputData || !InputData->MappingContext)
	{
		UE_LOG(LogTemp, Warning, TEXT("Cannot initialize player input."));
		return;
	}

	ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer();

	if (!LocalPlayer)
	{
		return;
	}

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
	{
		Subsystem->AddMappingContext(InputData->MappingContext, 0);
	}
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void APlayerCharacter::HandleInputAction(const FInputActionInstance& Instance)
{
	const UInputAction* SourceAction = Instance.GetSourceAction();

	if (!SourceAction || !InputData)
	{
		return;
	}

	for (const FPlayerInputBinding& Binding : InputData->InputBindings)
	{
		if (Binding.InputAction != SourceAction)
		{
			continue;
		}

		if (Binding.Action == EPlayerInputAction::None)
		{
			UE_LOG(LogTemp, Warning, TEXT("Input Action '%s' has no gameplay action assigned."), *SourceAction->GetName());
			return;
		}

		OnPlayerInputAction.Broadcast(Binding.Action, Instance.GetTriggerEvent(), Instance.GetValue());

		return;
	}
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInput || !InputData)
	{
		return;
	}

	for (const FPlayerInputBinding& Binding : InputData->InputBindings)
	{
		if (!Binding.InputAction)
		{
			continue;
		}

		EnhancedInput->BindAction(Binding.InputAction, Binding.TriggerEvent, this, &APlayerCharacter::HandleInputAction);
	}
}

