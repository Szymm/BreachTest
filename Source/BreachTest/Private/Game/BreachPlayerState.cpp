// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.


#include "Game/BreachPlayerState.h"
#include "Net/UnrealNetwork.h"


void ABreachPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ABreachPlayerState, Kills);
	DOREPLIFETIME(ABreachPlayerState, Deaths);
}
