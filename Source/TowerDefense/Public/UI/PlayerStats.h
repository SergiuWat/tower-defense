// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerStats.generated.h"

class UButton;
class UTextBlock;
class UGameplayAbility;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UPlayerStats : public UUserWidget
{
	GENERATED_BODY()

public:

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> StatsPointsText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> StrengthPointsText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> VitalityPointsText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> IntelligencePointsText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> AddStrengthButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> AddVitalityButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> AddIntelligenceButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SkillPointsText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> EarthLineAttackButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> DarkExplosionAttackButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> EarthProjectileAttackButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> BlockDamageButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> IceSpikesAttackButton;

	UPROPERTY(EditDefaultsOnly, Category = "Skills")
	TSubclassOf<UGameplayAbility> EarthLineAttackAbility;

	UPROPERTY(EditDefaultsOnly, Category = "Skills")
	TSubclassOf<UGameplayAbility> DarkExplosionAttackAbility;

	UPROPERTY(EditDefaultsOnly, Category = "Skills")
	TSubclassOf<UGameplayAbility> EarthProjectileAttackAbility;

	UPROPERTY(EditDefaultsOnly, Category = "Skills")
	TSubclassOf<UGameplayAbility> BlockDamageAbility;

	UPROPERTY(EditDefaultsOnly, Category = "Skills")
	TSubclassOf<UGameplayAbility> IceSpikesAttackAbility;

	void UpdateStats();

	void UpdateStatsPointsText();
	void UpdateStrengthPointsText();
	void UpdateVitalityPointsText();
	void UpdateIntelligencePointsText();

	void UpdateSkillPointsText();
	void UpdateSkillButtonsState();
	void UnlockSkill(TSubclassOf<UGameplayAbility> AbilityClass);

	UFUNCTION()
	void OnAddStrengthButtonPressed();

	UFUNCTION()
	void OnAddVitalityButtonPressed();

	UFUNCTION()
	void OnAddIntelligenceButtonPressed();

	UFUNCTION()
	void OnEarthLineAttackButtonPressed();

	UFUNCTION()
	void OnDarkExplosionAttackButtonPressed();

	UFUNCTION()
	void OnEarthProjectileAttackButtonPressed();

	UFUNCTION()
	void OnBlockDamageButtonPressed();

	UFUNCTION()
	void OnIceSpikesAttackButtonPressed();

	void UpdateButtonsState();



protected:
	virtual void NativeOnInitialized() override;
	
};
