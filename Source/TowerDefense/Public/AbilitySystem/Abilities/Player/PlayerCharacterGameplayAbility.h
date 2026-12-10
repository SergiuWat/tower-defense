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

private:

	TWeakObjectPtr<ATWDPlayerCharacter> CachedPlayerCharacter;
	TWeakObjectPtr<ATWDPlayerController> CachedPlayerController;
};
