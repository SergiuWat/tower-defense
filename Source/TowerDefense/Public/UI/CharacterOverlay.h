// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CharacterOverlay.generated.h"

class UProgressBar;
class UTextBlock;
class UTowerPanel;
class ATowerBase;
class UStructureManager;
class UPlayerStats;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UCharacterOverlay : public UUserWidget
{
	GENERATED_BODY()

public:

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> ManaBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> XpBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LevelText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> GoldText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> InteractionText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTowerPanel> TowerPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UStructureManager> StructureManager;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPlayerStats> PlayerStats;

	void UpdateHealth(float Health, float MaxHealth);
	void UpdateMana(float Mana, float MaxMana);
	void UpdateXp(float Xp, float MaxXp);
	void UpdateLevelText(float CurrentLevel);
	void UpdateGoldText(int32 CurrentGold);

	void ShowInteractionText(bool bShowText);
	void ShowTowerPanel(ATowerBase* SelectedTower);
	void ShowStructureManager();
	void HideStructureManager();
	void HideTowerPanel();
};
