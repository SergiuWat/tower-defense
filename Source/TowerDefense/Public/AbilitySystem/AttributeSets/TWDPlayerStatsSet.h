// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "TWDPlayerStatsSet.generated.h"

/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UTWDPlayerStatsSet : public UAttributeSet
{
	GENERATED_BODY()
	
public:

	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData Strength;

	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData Intelligence;

	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData Vitality;

	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData StatsPointsToSpend;

	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData SkillPointsToSpend;

	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Strength);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Intelligence);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Vitality);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, StatsPointsToSpend);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, SkillPointsToSpend);
};
