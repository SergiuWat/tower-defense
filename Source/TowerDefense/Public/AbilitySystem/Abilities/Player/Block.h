// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/Player/PlayerCharacterGameplayAbility.h"
#include "Block.generated.h"

class UAnimMontage;
class UNiagaraSystem;
class UNiagaraComponent;
struct FOnAttributeChangeData;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UBlock : public UPlayerCharacterGameplayAbility
{
	GENERATED_BODY()
	
public:

	UBlock();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	UPROPERTY(EditDefaultsOnly, Category = "Montages")
	TObjectPtr<UAnimMontage> BlockMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Block")
	TSubclassOf<UGameplayEffect> StaminaDrainEffectClass;

	UPROPERTY(EditDefaultsOnly, Category = "Block")
	TObjectPtr<UNiagaraSystem> BlockAuraVFX;

	UPROPERTY(Transient)
	TObjectPtr<UNiagaraComponent> ActiveShieldAura;

	FActiveGameplayEffectHandle StaminaDrainHandle;
	FDelegateHandle StaminaChangedHandle;

	void HandleStaminaChanged(const FOnAttributeChangeData& Data);

	UFUNCTION()
	void OnPlayAndWaitTaskEventTriggerCompleted();

private:

	UFUNCTION()
	void OnPlayAndWaitTaskEventTriggerInterrupted();
};
