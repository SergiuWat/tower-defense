// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/TWDGameplayAbility.h"
#include "LichShootProjectile.generated.h"

class AProjectileBase;
class UAnimMontage;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API ULichShootProjectile : public UTWDGameplayAbility
{
	GENERATED_BODY()
	
public:

	ULichShootProjectile();
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

private:

	UFUNCTION()
	void OnLaunchEvent(FGameplayEventData Payload);

	UFUNCTION()
	void OnPlayAndWaitTaskEventTriggerCompleted();

	UFUNCTION()
	void OnPlayAndWaitTaskEventTriggerInterrupted();

	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	TSubclassOf<AProjectileBase> ProjectileClass;

	UPROPERTY(EditDefaultsOnly, Category = "Montage")
	TObjectPtr<UAnimMontage> AttackMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	FName LaunchSocket;
};
