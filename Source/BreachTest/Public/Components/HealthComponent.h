// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BREACHTEST_API UHealthComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UHealthComponent();

    UFUNCTION(BlueprintCallable, Category="Health")
    void ApplyDamage(float DamageAmount);

    UFUNCTION(BlueprintPure, Category="Health")
    float GetHealth() const { return CurrentHealth; }

    UFUNCTION(BlueprintPure, Category="Health")
    bool IsDead() const { return CurrentHealth <= 0.0f; }

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Health")
    float MaxHealth = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Health")
    float CurrentHealth = 100.0f;
};