// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/TWDGameplayAbility.h"
#include "PlayerDeath.generated.h"

class ATWDPlayerController;
class UAnimMontage;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UPlayerDeath : public UTWDGameplayAbility
{
	GENERATED_BODY()
	
public:

	UPlayerDeath();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
	UPROPERTY(EditDefaultsOnly, Category = "Death")
	TObjectPtr<UAnimMontage> DeathMontage;

	TWeakObjectPtr<ATWDPlayerController> DeathController;

	UFUNCTION()
	void OnDeathMontageFinished();


};
