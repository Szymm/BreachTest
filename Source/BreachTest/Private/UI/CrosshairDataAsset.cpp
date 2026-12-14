// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.


#include "UI/CrosshairDataAsset.h"

const FCrosshairStyle& UCrosshairDataAsset::GetStyle(ETargetingType Type) const
{
	if (const FCrosshairStyle* FoundStyle = TargetStyles.Find(Type))
	{
		return *FoundStyle;
	}

	return DefaultStyle;
}