// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/Player/PlayerCharacterGameplayAbility.h"
#include "PlayerEarthLineAttack.generated.h"

class UNiagaraSystem;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UPlayerEarthLineAttack : public UPlayerCharacterGameplayAbility
{
	GENERATED_BODY()
	
public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	UPROPERTY(EditDefaultsOnly, Category = "Spell Properties")
	float LineLength = 1000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Spell Properties")
	float LineWidth = 200.f;

	UPROPERTY(EditDefaultsOnly, Category = "Spell Properties")
	float LineHeight = 180;
	
	UPROPERTY(EditDefaultsOnly, Category = "Spell Properties")
	float BaseDamage = 30;

	UPROPERTY(EditDefaultsOnly, Category = "Spell Properties")
	float DamagePerIntelligence = 1.f;

	UPROPERTY(EditDefaultsOnly, Category = "Spell Properties")
	TSubclassOf<UGameplayEffect> DamageEffectClass;

	UPROPERTY(EditDefaultsOnly, Category = "Spell Properties")
	TObjectPtr<UNiagaraSystem> SpellVFX;

	UPROPERTY(EditDefaultsOnly, Category = "Spell Properties")
	bool bDrawDebugBox = false;
};
