// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.


#include "Game/BreachGameMode.h"
#include "Player/PlayerCharacter.h"

ABreachGameMode::ABreachGameMode()
{
    DefaultPawnClass = APlayerCharacter::StaticClass();
}