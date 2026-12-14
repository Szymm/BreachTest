// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Game/TargetingTypes.h"
#include "TargetingComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTargetingChanged, const FTargetingResult&, TargetingResult);

UCLASS(ClassGroup=(Gameplay), meta=(BlueprintSpawnableComponent))
class BREACHTEST_API UTargetingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UTargetingComponent();

	UFUNCTION(BlueprintPure, Category="Targeting")
	const FTargetingResult& GetCurrentTargetingResult() const;

	UPROPERTY(BlueprintAssignable, Category="Targeting")
	FOnTargetingChanged OnTargetingChanged;

protected:
	virtual void BeginPlay() override;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	void PerformTrace();

	FTargetingResult ClassifyHit(const FHitResult& Hit) const;

	bool IsSameTarget(const FTargetingResult& A, const FTargetingResult& B) const;

	UPROPERTY(EditDefaultsOnly, Category="Targeting")
	float TraceDistance = 5000.f;

	UPROPERTY(EditDefaultsOnly, Category="Targeting")
	TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;

	FTargetingResult CurrentTargetingResult;
};
