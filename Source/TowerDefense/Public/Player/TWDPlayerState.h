// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "GameplayAbilitySpec.h"
#include "TWDPlayerState.generated.h"


DECLARE_MULTICAST_DELEGATE_OneParam(FOnGoldChanged, int32);

class UTWDHealthSet;
class UTWDManaSet;
class UTWDLevelSet;
class UTWDStaminaSet;
class UTWDPlayerStatsSet;
class UTWDAbilitySystemComponent;
class UGameplayAbility;
class UNiagaraSystem;
class USoundBase;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API ATWDPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:
	ATWDPlayerState();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	FOnGoldChanged OnGoldChanged;

	UPROPERTY(EditDefaultsOnly, Category = "Gold")
	int32 RestoreHPCost = 30;

	void AddGold(int32 Amount);
	bool TrySpendGold(int32 Cost);
	void RestorePlayerFullHp();
	void RestoreResourcesAfterDeath();
	void GrantLevelReward(int32 OldLevel, int32 NewLevel);

	void AddStrengthPoints(int32 PointsToAdd);
	void AddVitalityPoints(int32 PointsToAdd);
	void AddIntelligencePoints(int32 PointsToAdd);

	bool AreTherePointsAvailableToSpend();


	bool CanUnlockSkill(TSubclassOf<UGameplayAbility> AbilityClass) const;
	bool TryUnlockSkill(TSubclassOf<UGameplayAbility> AbilityClass);

	int32 MaxSpellSlots = 4;
	FGameplayAbilitySpecHandle GetSpellSlotHandle(int32 SlotIndex) const;

	UPROPERTY(EditDefaultsOnly, Category = "Gold")
	float MaxHealthPerVitality = 20.f;

	UPROPERTY(EditDefaultsOnly, Category = "Gold")
	float MaxManaPerIntelligence = 15.f;

	UPROPERTY(EditDefaultsOnly, Category = "Gold")
	float MaxStaminaPerStrength = 10.f;

	UPROPERTY(EditDefaultsOnly, Category = "Level|VFX")
	TObjectPtr<UNiagaraSystem> LevelUpVFX;

	UPROPERTY(EditDefaultsOnly, Category = "Level|SFX")
	TObjectPtr<USoundBase> LevelUpSoundEffect;

	UPROPERTY(EditDefaultsOnly, Category = "Level")
	int SkillPointsPerLevel = 2;

private:

	UPROPERTY(VisibleAnywhere, Category = "Abilities")
	TObjectPtr<UTWDAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UTWDHealthSet> HealthSet;

	UPROPERTY()
	TObjectPtr<UTWDManaSet> ManaSet;

	UPROPERTY()
	TObjectPtr<UTWDPlayerStatsSet> PlayerStatsSet;

	UPROPERTY()
	TObjectPtr<UTWDLevelSet> LevelSet;

	UPROPERTY(Transient)
	TArray<FGameplayAbilitySpecHandle> SpellSlots;

	UPROPERTY()
	TObjectPtr<UTWDStaminaSet> StaminaSet;

	UPROPERTY(EditDefaultsOnly, Category = "Gold")
	int32 Gold = 0;

public:

	FORCEINLINE int32 GetGold() const { return Gold; }
};
