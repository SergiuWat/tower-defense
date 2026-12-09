// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AttributeSets/TWDStaminaSet.h"
#include "GameplayEffectExtension.h"

void UTWDStaminaSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
    Super::PostGameplayEffectExecute(Data);

    if (Data.EvaluatedData.Attribute == GetMaxStaminaAttribute())
    {
        if (GetMaxStamina() < 0.f)
        {
            SetMaxStamina(0.f);
        }
    }
    else if (Data.EvaluatedData.Attribute != GetStaminaAttribute())
    {
        return;
    }

    const float ClampedStamina = FMath::Clamp(GetStamina(), 0.f, GetMaxStamina());

    if (GetStamina() != ClampedStamina)
    {
        SetStamina(ClampedStamina);
    }
}
