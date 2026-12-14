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
#include "Components/HealthComponent.h"
#include "Player/PlayerMovementComponent.h"
#include "Input/InputMappingContextTypes.h"


APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 350.0f;
	CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, 70.0f));
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bDoCollisionTest = true;
	CameraBoom->bEnableCameraLag = false;
	
	
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom);
	FollowCamera->bUsePawnControlRotation = false;
	FollowCamera->SetFieldOfView(90.0f);

	JumpMaxHoldTime = 0.2f;

	MovementComponent = CreateDefaultSubobject<UPlayerMovementComponent>(TEXT("MovementComponent"));
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	// TODO: Replace with character mesh
	GetMesh()->SetVisibility(false);
	GetMesh()->SetHiddenInGame(true);
}

void APlayerCharacter::PawnClientRestart()
{
	Super::PawnClientRestart();

	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (!PlayerController || !InputData || InputData->MappingContexts.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("Cannot initialize player input."));
		return;
	}

	ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer();

	if (!LocalPlayer)
	{
		return;
	}

	if (UInputMappingContext* Context = InputData->GetMappingContext(EInputMappingContextType::Gameplay))
	{
		AddInputMappingContext(Context, 0);
	}
}

void APlayerCharacter::AddInputMappingContext(UInputMappingContext* MappingContext, int32 Priority)
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC)
	{
		return;
	}

	ULocalPlayer* LocalPlayer = PC->GetLocalPlayer();
	if (!LocalPlayer)
	{
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (Subsystem && MappingContext)
	{
		Subsystem->AddMappingContext(MappingContext, Priority);
	}
}

void APlayerCharacter::DebugNetworkRole() const
{
	const ENetRole NetRole = GetLocalRole();

	const FString RoleName =
		NetRole == ROLE_Authority ? TEXT("Authority") :
		NetRole == ROLE_AutonomousProxy ? TEXT("AutonomousProxy") :
		NetRole == ROLE_SimulatedProxy ? TEXT("SimulatedProxy") :
		TEXT("None");

	UE_LOG(LogTemp,Warning,TEXT("Player: %s | Role: %s | LocallyControlled: %s"), *GetName(), *RoleName,IsLocallyControlled() ? TEXT("true") : TEXT("false"));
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

