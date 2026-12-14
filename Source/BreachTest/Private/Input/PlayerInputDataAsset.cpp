// Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#include "Input/PlayerInputDataAsset.h"

UInputMappingContext* UPlayerInputDataAsset::GetMappingContext(EInputMappingContextType Type) const
{
	const TObjectPtr<UInputMappingContext>* Context = MappingContexts.Find(Type);
	return Context ? Context->Get() : nullptr;
}