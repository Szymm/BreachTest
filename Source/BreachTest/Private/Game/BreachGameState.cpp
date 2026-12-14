// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.


#include "Game/BreachGameState.h"
#include "Net/UnrealNetwork.h"


void ABreachGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ABreachGameState, AttackersScore);
	DOREPLIFETIME(ABreachGameState, DefendersScore);
}
