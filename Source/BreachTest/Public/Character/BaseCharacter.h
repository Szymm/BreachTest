// Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BaseCharacter.generated.h"

class UCharacterMovementDataAsset;

UCLASS(Abstract, Blueprintable)
class BREACHTEST_API ABaseCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ABaseCharacter();
	
	const UCharacterMovementDataAsset* GetMovementData() const;

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Configuration")
	TObjectPtr<UCharacterMovementDataAsset> MovementData;

	virtual void PostInitializeComponents() override;

	void ApplyMovementConfiguration() const;
};