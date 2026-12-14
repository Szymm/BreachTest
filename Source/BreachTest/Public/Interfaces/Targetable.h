// Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/TargetingComponent.h"
#include "UObject/Interface.h"
#include "Targetable.generated.h"

class UPrimitiveComponent;

UINTERFACE(BlueprintType)
class BREACHTEST_API UTargetable : public UInterface
{
	GENERATED_BODY()
};

class BREACHTEST_API ITargetable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Targeting")
	ETargetingType GetTargetingType(UPrimitiveComponent* HitComponent) const;
};