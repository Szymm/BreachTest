// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "BreachGameState.generated.h"


UCLASS()
class BREACHTEST_API ABreachGameState : public AGameStateBase
{
	GENERATED_BODY()
	
public:

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 AttackersScore = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 DefendersScore = 0;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProp) const override;
};
