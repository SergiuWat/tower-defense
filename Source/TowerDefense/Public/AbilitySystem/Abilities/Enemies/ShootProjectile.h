// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/TWDGameplayAbility.h"
#include "ShootProjectile.generated.h"

class UAnimMontage;
class AProjectileBase;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UShootProjectile : public UTWDGameplayAbility
{
	GENERATED_BODY()

public:

	UShootProjectile();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
	UPROPERTY(EditDefaultsOnly, Category = "Montage")
	TObjectPtr<UAnimMontage> AttackMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Montage")
	TObjectPtr<UAnimMontage> BowMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	TSubclassOf<AProjectileBase> ArrowToSpawnClass;

private:

	UPROPERTY()
	TObjectPtr<AProjectileBase> LoadedArrow;

	void ActivateAnimationOnBow();

	UFUNCTION()
	void ShootProjectile(FGameplayEventData Payload);

	UFUNCTION()
	void OnPlayAndWaitTaskEventBlendIn();

	UFUNCTION()
	void OnPlayAndWaitTaskEventTriggerCompleted();

	UFUNCTION()
	void OnPlayAndWaitTaskEventTriggerInterrupted();
};
