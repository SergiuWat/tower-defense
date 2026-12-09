// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AttributeSets/TWDManaSet.h"

void UTWDManaSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

    const float ClampedMana = FMath::Clamp(GetMana(), 0.f, GetMaxMana());

    if (GetMana() != ClampedMana)
    {
        SetMana(ClampedMana);
    }
}