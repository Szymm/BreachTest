// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BreachGameMode.generated.h"

UCLASS()
class BREACHTEST_API ABreachGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:

    ABreachGameMode();
    
    virtual void InitGameState() override;
    
    void AddAttackersScore(int32 Points);
};