// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TowerPanel.generated.h"

class UProgressBar;
class UTextBlock;
class UButton;
class ATowerBase;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UTowerPanel : public UUserWidget
{
	GENERATED_BODY()
	
public:

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TowerNameText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TowerStateText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TowerHPText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CurrentDamageText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> UpgradeDamageLevelText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> DamageUpgradeCostText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> UpgradeHealthLevelText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> HealthUpgradeCostText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> RepairCostText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> RebuildCostText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> UpgradeDamageButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> UpgradeHealthButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> RepairButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> RebuildButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> DestroyButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> TowerHPProgressBar;

	void ActivateTowerPanel(ATowerBase* SelectedTower);
	void DezactivateTowerPanel();
	void UpdateTowerPanelData(ATowerBase* SelectedTower);

	void UpdateTowerNameText(ATowerBase* SelectedTower);
	void UpdateTowerStateText(ATowerBase* SelectedTower);
	void UpdateTowerHpText(ATowerBase* SelectedTower);
	void UpdateCurrentDamageText(ATowerBase* SelectedTower);
	void UpdateTowerHPProgressBar(ATowerBase* SelectedTower);
	void UpdateUpgradeDamageLevelText(ATowerBase* SelectedTower);
	void UpdateDamageUpgradeCostText(ATowerBase* SelectedTower);
	void UpdateUpgradeHealthLevelText(ATowerBase* SelectedTower);
	void UpdateHealthUpgradeCostText(ATowerBase* SelectedTower);
	void UpdateRepairCostText(ATowerBase* SelectedTower);
	void UpdateRebuildCostText(ATowerBase* SelectedTower);

	UFUNCTION()
	void OnUpgradeDamageButtonPressed();

	UFUNCTION()
	void OnUpgradeHealthButtonPressed();

	UFUNCTION()
	void OnRepairButtonPressed();

	UFUNCTION()
	void OnRebuilButtonPressed();

	UFUNCTION()
	void OnDestroyButtonPressed();


protected:
	virtual void NativeOnInitialized() override;

private:
	UPROPERTY()
	TWeakObjectPtr<ATowerBase> CachedTowerBase;
};
