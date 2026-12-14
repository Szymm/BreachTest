// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#pragma once

#pragma once

#include "CoreMinimal.h"
#include "Components/TargetingComponent.h"
#include "Engine/DataAsset.h"
#include "CrosshairDataAsset.generated.h"

class UTexture2D;

USTRUCT(BlueprintType)
struct FCrosshairStyle
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTexture2D> Texture = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FLinearColor Color = FLinearColor::White;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FVector2D Size = FVector2D(4.f, 4.f);
};

UCLASS(BlueprintType)
class BREACHTEST_API UCrosshairDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	const FCrosshairStyle& GetStyle(ETargetingType Type) const;

private:
	UPROPERTY(EditDefaultsOnly, Category="Crosshair")
	FCrosshairStyle DefaultStyle;

	UPROPERTY(EditDefaultsOnly, Category="Crosshair")
	TMap<ETargetingType, FCrosshairStyle> TargetStyles;
};