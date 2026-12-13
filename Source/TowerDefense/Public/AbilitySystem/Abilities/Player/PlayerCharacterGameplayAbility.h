// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/TWDGameplayAbility.h"
#include "PlayerCharacterGameplayAbility.generated.h"

class ATWDPlayerCharacter;
class ATWDPlayerController;
class UPlayerCharacterCombatComponent;
class UTexture2D;
class USoundBase;
class UCameraShakeBase;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UPlayerCharacterGameplayAbility : public UTWDGameplayAbility
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	ATWDPlayerCharacter* GetPlayerCharacterFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	ATWDPlayerController* GetPlayerControllerFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	UPlayerCharacterCombatComponent* GetPlayerCombatComponent() const;

	UPROPERTY(EditDefaultsOnly, Category = "Ability Bar")
	bool bUsesAbilitySlot = false;

	UPROPERTY(EditDefaultsOnly, Category = "Ability Bar")
	TObjectPtr<UTexture2D> AbilityIcon;

	UPROPERTY(EditDefaultsOnly, Category = "Audio")
	TObjectPtr<USoundBase> CastSound;

	void PlayCastSoundAtLocation(const FVector& Location) const;

	//
	// Melee impact hit
	//

	UPROPERTY(EditDefaultsOnly, Category = "Impact")
	TSubclassOf<UCameraShakeBase> ImpactCameraShake;

	UPROPERTY(EditDefaultsOnly, Category = "Impact")
	float CameraShakeScale = 1.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Impact")
	float HitStopDuration = 0.06f;

	UPROPERTY(EditDefaultsOnly, Category = "Impact")
	float HitStopTimeDilation = 0.05f;

	UPROPERTY(EditDefaultsOnly, Category = "Impact")
	float FinisherImpactMultiplier = 1.5f;

	void PlayAbilityImpact(float ImpactMultiplier = 1.f);

private:

	TWeakObjectPtr<ATWDPlayerCharacter> CachedPlayerCharacter;
	TWeakObjectPtr<ATWDPlayerController> CachedPlayerController;
};
