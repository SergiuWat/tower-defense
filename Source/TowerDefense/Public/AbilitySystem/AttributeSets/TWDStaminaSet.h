// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "TWDStaminaSet.generated.h"

/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UTWDStaminaSet : public UAttributeSet
{
	GENERATED_BODY()

public:

	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	UPROPERTY(BlueprintReadOnly, Category = "Stamina")
	FGameplayAttributeData Stamina;

	UPROPERTY(BlueprintReadOnly, Category = "Stamina")
	FGameplayAttributeData MaxStamina;
	
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Stamina);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, MaxStamina);
};
