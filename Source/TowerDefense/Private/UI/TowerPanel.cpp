// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/TowerPanel.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Towers/TowerBase.h"
#include "AbilitySystem/AttributeSets/TWDHealthSet.h"
#include "AbilitySystemComponent.h"
#include "Player/TWDPlayerState.h"
void UTowerPanel::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	

	bool bAreButtonsValid = IsValid(UpgradeDamageButton) &&
							IsValid(UpgradeHealthButton) &&
							IsValid(RepairButton) &&
							IsValid(RebuildButton) &&
							IsValid(DestroyButton);
	if (bAreButtonsValid)
	{
		RebuildButton->SetIsEnabled(false);

		UpgradeDamageButton->OnClicked.AddDynamic(this, &UTowerPanel::OnUpgradeDamageButtonPressed);
		UpgradeHealthButton->OnClicked.AddDynamic(this, &UTowerPanel::OnUpgradeHealthButtonPressed);
		RepairButton->OnClicked.AddDynamic(this, &UTowerPanel::OnRepairButtonPressed);
		RebuildButton->OnClicked.AddDynamic(this, &UTowerPanel::OnRebuilButtonPressed);
		//DestroyButton->OnClicked.AddDynamic(this, &UTowerPanel::OnDestroyButtonPressed);
		DestroyButton->SetIsEnabled(false);
	}

}

void UTowerPanel::ActivateTowerPanel(ATowerBase* SelectedTower)
{
	if (!IsValid(SelectedTower)) return;

	SetVisibility(ESlateVisibility::Visible);

	RebuildButton->SetIsEnabled(SelectedTower->bIsTowerDestroyed);
	RepairButton->SetIsEnabled(SelectedTower->IsTowerDamaged() && !SelectedTower->bIsTowerDestroyed);

	CachedTowerBase = SelectedTower;
	UpdateTowerPanelData(SelectedTower);
}

void UTowerPanel::DezactivateTowerPanel()
{
	SetVisibility(ESlateVisibility::Collapsed);
	CachedTowerBase = nullptr;
}

void UTowerPanel::UpdateTowerPanelData(ATowerBase* SelectedTower)
{
	UpdateTowerNameText(SelectedTower);
	UpdateTowerStateText(SelectedTower);
	UpdateTowerHpText(SelectedTower);
	UpdateCurrentDamageText(SelectedTower);
	UpdateTowerHPProgressBar(SelectedTower);
	UpdateUpgradeDamageLevelText(SelectedTower);
	UpdateDamageUpgradeCostText(SelectedTower);
	UpdateUpgradeHealthLevelText(SelectedTower);
	UpdateHealthUpgradeCostText(SelectedTower);
	UpdateRepairCostText(SelectedTower);
	UpdateRebuildCostText(SelectedTower);
}

void UTowerPanel::UpdateTowerNameText(ATowerBase* SelectedTower)
{
	if (!IsValid(SelectedTower)|| !IsValid(TowerNameText)) return;

	TowerNameText->SetText(FText::FromString(SelectedTower->TowerName));
}

void UTowerPanel::UpdateTowerStateText(ATowerBase* SelectedTower)
{
	if (!IsValid(SelectedTower) || !IsValid(TowerStateText)) return;

	TowerStateText->SetText(SelectedTower->bIsTowerDestroyed ? FText::FromString("Destroyed") : FText::FromString("Active"));
}

void UTowerPanel::UpdateTowerHpText(ATowerBase* SelectedTower)
{
	if (!IsValid(SelectedTower) || !IsValid(TowerHPText)) return;

	UAbilitySystemComponent* TowerASC = SelectedTower->GetAbilitySystemComponent();

	if (!IsValid(TowerASC)) return;

	const UTWDHealthSet* HealthSet = TowerASC->GetSet<UTWDHealthSet>();
	
	if (!IsValid(HealthSet)) return;

	FString HPText = FString::Printf(TEXT("%.0f / %.0f"), HealthSet->GetHealth(), HealthSet->GetMaxHealth());
	TowerHPText->SetText(FText::FromString(HPText));
}

void UTowerPanel::UpdateCurrentDamageText(ATowerBase* SelectedTower)
{
	if (!IsValid(SelectedTower) || !IsValid(CurrentDamageText)) return;

	FString CurrentDmgText = FString::Printf(TEXT("Current Damage: %.0f"), SelectedTower->Damage);

	CurrentDamageText->SetText(FText::FromString(CurrentDmgText));
}

void UTowerPanel::UpdateTowerHPProgressBar(ATowerBase* SelectedTower)
{
	if (!IsValid(SelectedTower) || !IsValid(TowerHPProgressBar)) return;

	UAbilitySystemComponent* TowerASC = SelectedTower->GetAbilitySystemComponent();

	if (!IsValid(TowerASC)) return;

	const UTWDHealthSet* HealthSet = TowerASC->GetSet<UTWDHealthSet>();

	if (!IsValid(HealthSet)) return;
	if (HealthSet->GetMaxHealth() <= 0) return;

	float HPPercent = FMath::Clamp(HealthSet->GetHealth() / HealthSet->GetMaxHealth(), 0, 1);
	TowerHPProgressBar->SetPercent(HPPercent);
}

void UTowerPanel::UpdateUpgradeDamageLevelText(ATowerBase* SelectedTower)
{
	if (!IsValid(SelectedTower) || !IsValid(UpgradeDamageLevelText)) return;

	FString LevelText = FString::Printf(TEXT("%d / %d"), SelectedTower->DamageLevel, SelectedTower->MaxUpgradeLevel);

	UpgradeDamageLevelText->SetText(FText::FromString(LevelText));

}

void UTowerPanel::UpdateDamageUpgradeCostText(ATowerBase* SelectedTower)
{
	if (!IsValid(SelectedTower) || !IsValid(DamageUpgradeCostText)) return;

	FString UpgradeCost = FString::Printf(TEXT("Gold: %d"), SelectedTower->DamageUpgradeCost);

	DamageUpgradeCostText->SetText(FText::FromString(UpgradeCost));
}

void UTowerPanel::UpdateUpgradeHealthLevelText(ATowerBase* SelectedTower)
{
	if (!IsValid(SelectedTower) || !IsValid(UpgradeHealthLevelText)) return;

	FString LevelText = FString::Printf(TEXT("%d / %d"), SelectedTower->HealthLevel, SelectedTower->MaxUpgradeLevel);

	UpgradeHealthLevelText->SetText(FText::FromString(LevelText));
}

void UTowerPanel::UpdateHealthUpgradeCostText(ATowerBase* SelectedTower)
{
	if (!IsValid(SelectedTower) || !IsValid(HealthUpgradeCostText)) return;

	FString UpgradeCost = FString::Printf(TEXT("Gold: %d"), SelectedTower->HealthUpgradeCost);

	HealthUpgradeCostText->SetText(FText::FromString(UpgradeCost));
}

void UTowerPanel::UpdateRepairCostText(ATowerBase*  SelectedTower)
{
	if (!IsValid(SelectedTower) || !IsValid(RepairCostText)) return;

	FString RepairCost = FString::Printf(TEXT("Gold: %d"), SelectedTower->GetRepairCost());

	RepairCostText->SetText(FText::FromString(RepairCost));
}

void UTowerPanel::UpdateRebuildCostText(ATowerBase* SelectedTower)
{
	if (!IsValid(SelectedTower) || !IsValid(RebuildCostText)) return;

	FString RebuildCost = FString::Printf(TEXT("Gold: %d"), SelectedTower->GetRebuildCost());

	RebuildCostText->SetText(FText::FromString(RebuildCost));
}

void UTowerPanel::OnUpgradeDamageButtonPressed()
{
	if (!CachedTowerBase.IsValid()) return;

	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState)) return;

	// if I have time I will make it show a message like not enough money to upgrade
	CachedTowerBase->TryUpgradeDamage(PlayerState);
	UpdateUpgradeDamageLevelText(CachedTowerBase.Get());
	UpdateCurrentDamageText(CachedTowerBase.Get());
}

void UTowerPanel::OnUpgradeHealthButtonPressed()
{
	if (!CachedTowerBase.IsValid()) return;

	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState)) return;

	// if I have time I will make it show a message like not enough money to upgrade
	CachedTowerBase->TryUpgradeHealth(PlayerState);
	UpdateTowerHpText(CachedTowerBase.Get());
	UpdateTowerHPProgressBar(CachedTowerBase.Get());
	UpdateUpgradeHealthLevelText(CachedTowerBase.Get());
}

void UTowerPanel::OnRepairButtonPressed()
{
	if (!CachedTowerBase.IsValid()) return;

	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState)) return;

	// if I have time I will make it show a message like not enough money to upgrade
	if (CachedTowerBase->TryRepair(PlayerState))
	{
		UpdateTowerHpText(CachedTowerBase.Get());
		UpdateTowerHPProgressBar(CachedTowerBase.Get());
		RepairButton->SetIsEnabled(CachedTowerBase->IsTowerDamaged() && !CachedTowerBase->bIsTowerDestroyed);
	}

}

void UTowerPanel::OnRebuilButtonPressed()
{
	if (!CachedTowerBase.IsValid()) return;

	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState)) return;

	// if I have time I will make it show a message like not enough money to upgrade
	if (CachedTowerBase->TryRebuild(PlayerState))
	{
		UpdateTowerHpText(CachedTowerBase.Get());
		UpdateTowerHPProgressBar(CachedTowerBase.Get());
		UpdateTowerStateText(CachedTowerBase.Get());
		RebuildButton->SetIsEnabled(CachedTowerBase->bIsTowerDestroyed);
	}

}

void UTowerPanel::OnDestroyButtonPressed()
{
	CachedTowerBase->ClearTower();
}
