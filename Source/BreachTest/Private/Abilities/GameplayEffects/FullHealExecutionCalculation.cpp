// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.


#include "Abilities/GameplayEffects/FullHealExecutionCalculation.h"
#include "Abilities/Attributes/BaseAttributeSet.h"

namespace
{
	struct FFullHealStatics
	{
		FGameplayEffectAttributeCaptureDefinition HealthDef;
		FGameplayEffectAttributeCaptureDefinition MaxHealthDef;

		FFullHealStatics() : 
			HealthDef(UBaseAttributeSet::GetHealthAttribute(), EGameplayEffectAttributeCaptureSource::Target,false)
			, MaxHealthDef(UBaseAttributeSet::GetMaxHealthAttribute(), EGameplayEffectAttributeCaptureSource::Target,false)
		{}
	};

	const FFullHealStatics& GetFullHealStatics()
	{
		static const FFullHealStatics Statics;
		return Statics;
	}
}

UFullHealExecutionCalculation::UFullHealExecutionCalculation()
{
	const FFullHealStatics& Statics = GetFullHealStatics();

	RelevantAttributesToCapture.Add(Statics.HealthDef);
	RelevantAttributesToCapture.Add(Statics.MaxHealthDef);
}

void UFullHealExecutionCalculation::Execute_Implementation(
	const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	FGameplayEffectCustomExecutionOutput& OutExecutionOutput
) const
{
	const FFullHealStatics& Statics = GetFullHealStatics();

	FAggregatorEvaluateParameters EvaluationParameters;

	float Health = 0.f;
	float MaxHealth = 0.f;

	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
		Statics.HealthDef,
		EvaluationParameters,
		Health
	);

	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
		Statics.MaxHealthDef,
		EvaluationParameters,
		MaxHealth
	);

	const float HealAmount = FMath::Max(0.f, MaxHealth - Health);

	if (HealAmount <= 0.f)
	{
		return;
	}

	OutExecutionOutput.AddOutputModifier(
		FGameplayModifierEvaluatedData(
			UBaseAttributeSet::GetHealthAttribute(),
			EGameplayModOp::Additive,
			HealAmount
		)
	);
}