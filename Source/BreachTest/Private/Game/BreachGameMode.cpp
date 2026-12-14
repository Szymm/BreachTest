// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.


#include "Game/BreachGameMode.h"

#include "Game/BreachGameState.h"
#include "Game/BreachPlayerState.h"
#include "Player/PlayerCharacter.h"

ABreachGameMode::ABreachGameMode()
{
    DefaultPawnClass = APlayerCharacter::StaticClass();
    GameStateClass = ABreachGameState::StaticClass();
    PlayerStateClass = ABreachPlayerState::StaticClass();
}

void ABreachGameMode::InitGameState()
{
    Super::InitGameState();
    
    if (GameState)
    {
        UE_LOG(LogTemp, Warning, TEXT("GameState class: %s"), *GameState->GetClass()->GetName()
        );
    }
}

void ABreachGameMode::AddAttackersScore(int32 Points)
{
    ABreachGameState* BreachGameState = GetGameState<ABreachGameState>();

    if (!BreachGameState)
    {
        return;
    }

    BreachGameState->AttackersScore += Points;
}
