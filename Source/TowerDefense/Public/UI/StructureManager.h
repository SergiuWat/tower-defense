// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StructureManager.generated.h"

class ATowerBase;
class UTowerPanel;
class UTowerRow;
class UVerticalBox;
class UButton;
class UTextBlock;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UStructureManager : public UUserWidget
{
	GENERATED_BODY()

public:

	void OpenManagerWindow(UTowerPanel* TowerPanel);
	void RefreshTowerList();

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> TowerList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> RepairAllTowersButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> RestoreFullHPButton;
	
	UPROPERTY(EditDefaultsOnly, Category = "Tower|UI")
	TSubclassOf<UTowerRow> TowerRowClass;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> HealFullHPCostText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> RepailAllCostText;

	TWeakObjectPtr<UTowerPanel> TowerDetailsPanel;


	void UpdateHealPlayerCost();
	void UpdateFullRepairCost();

	UFUNCTION()
	void HandleTowerSelected(ATowerBase* SelectedTower);

	UFUNCTION()
	void OnRepairAllTowersButtonPressed();

	UFUNCTION()
	void OnRestoreFullHPButtonPressed();

protected:
	virtual void NativeOnInitialized() override;

private:

	int32 TotalRepairTowersCost;

	void RefreshTowerCost();
};
