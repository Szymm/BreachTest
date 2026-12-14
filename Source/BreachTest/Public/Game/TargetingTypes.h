// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#include "CoreMinimal.h"
#include "Engine/EngineTypes.h"
#include "TargetingTypes.generated.h"

#pragma once

UENUM(BlueprintType)
enum class ETargetingType : uint8
{
	None,
	Enemy,
	Friendly,
	Interactable,
	DebugButton
};

USTRUCT(BlueprintType)
struct FTargetingResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	ETargetingType Type = ETargetingType::None;

	UPROPERTY(BlueprintReadOnly)
	FHitResult HitResult;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<AActor> HitActor = nullptr;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UPrimitiveComponent> HitComponent = nullptr;

	bool IsValid() const
	{
		return Type != ETargetingType::None;
	}
};