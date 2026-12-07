// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/Player/PlayerCharacterGameplayAbility.h"
#include "PlayerAreaDamage.generated.h"

class UNiagaraSystem;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UPlayerAreaDamage : public UPlayerCharacterGameplayAbility
{
	GENERATED_BODY()
	
public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	UPROPERTY(EditDefaultsOnly, Category = "Area Damage")
	float Radius = 400.f;

	UPROPERTY(EditDefaultsOnly, Category = "Area Damage")
	float BaseDamage = 30.f;

	UPROPERTY(EditDefaultsOnly, Category = "Area Damage")
	float DamagePerIntelligence = 1.f;

	UPROPERTY(EditDefaultsOnly, Category = "Area Damage")
	TSubclassOf<UGameplayEffect> DamageEffectClass;

	UPROPERTY(EditDefaultsOnly, Category = "Area Damage")
	TObjectPtr<UNiagaraSystem> SpellVFX;
};
