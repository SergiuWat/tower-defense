// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/StructureManager.h"
#include "UI/TowerPanel.h"
#include "UI/TowerRow.h"
#include "Components/VerticalBox.h"
#include "Kismet/GameplayStatics.h"
#include "Towers/TowerBase.h"
#include "Components/Button.h"
#include "Player/TWDPlayerState.h"
#include "Components/TextBlock.h"

void UStructureManager::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(RepairAllTowersButton) && IsValid(RestoreFullHPButton))
	{
		RepairAllTowersButton->OnClicked.AddDynamic(this, &UStructureManager::OnRepairAllTowersButtonPressed);
		RestoreFullHPButton->OnClicked.AddDynamic(this, &UStructureManager::OnRestoreFullHPButtonPressed);
	}
}

void UStructureManager::OpenManagerWindow(UTowerPanel* TowerPanel)
{
	if (!IsValid(TowerPanel)) return;

	TowerDetailsPanel = TowerPanel;
	TowerPanel->DezactivateTowerPanel();
	RefreshTowerList();
	RefreshTowerCost();
	UpdateHealPlayerCost();
	UpdateFullRepairCost();
	SetVisibility(ESlateVisibility::Visible);
}

void UStructureManager::RefreshTowerList()
{
	if (!IsValid(TowerList) || !IsValid(TowerRowClass)) return;

	TowerList->ClearChildren();

	TArray<AActor*> FoundTowers;

	UGameplayStatics::GetAllActorsOfClass(this, ATowerBase::StaticClass(), FoundTowers);

	for (AActor* FoundTower : FoundTowers)
	{
		ATowerBase* Tower = Cast<ATowerBase>(FoundTower);

		if (!IsValid(Tower)) continue;

		UTowerRow* TowerRow = CreateWidget<UTowerRow>(GetOwningPlayer(), TowerRowClass);
		if (!IsValid(TowerRow)) continue;

		TowerRow->InitializeWithTower(Tower);
		TowerRow->OnTowerSelected.AddDynamic(this, &UStructureManager::HandleTowerSelected);
		TowerList->AddChildToVerticalBox(TowerRow);
	}
}

void UStructureManager::UpdateHealPlayerCost()
{
	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState) || !IsValid(HealFullHPCostText)) return;

	FString HealthCost = FString::Printf(TEXT("Gold: %d"), PlayerState->RestoreHPCost);
	
	HealFullHPCostText->SetText(FText::FromString(HealthCost));
}

void UStructureManager::UpdateFullRepairCost()
{
	if (!IsValid(RepailAllCostText)) return;
	RefreshTowerCost();

	FString FullRepairCost = FString::Printf(TEXT("Gold: %d"), TotalRepairTowersCost);

	RepailAllCostText->SetText(FText::FromString(FullRepairCost));
}

void UStructureManager::HandleTowerSelected(ATowerBase * SelectedTower)
{
	if (TowerDetailsPanel.IsValid() && IsValid(SelectedTower))
	{
		TowerDetailsPanel->ActivateTowerPanel(SelectedTower);
	}
}

void UStructureManager::RefreshTowerCost()
{
	TotalRepairTowersCost = 0;

	TArray<AActor*> FoundTowers;

	UGameplayStatics::GetAllActorsOfClass(this, ATowerBase::StaticClass(), FoundTowers);

	for (AActor* FoundTower : FoundTowers)
	{
		ATowerBase* Tower = Cast<ATowerBase>(FoundTower);

		if (!IsValid(Tower)) continue;

		TotalRepairTowersCost += Tower->GetRepairCost();
	}
}

void UStructureManager::OnRepairAllTowersButtonPressed()
{
	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState)) return;

	if (PlayerState->GetGold() < TotalRepairTowersCost) return;

	TArray<AActor*> FoundTowers;

	UGameplayStatics::GetAllActorsOfClass(this, ATowerBase::StaticClass(), FoundTowers);

	for (AActor* FoundTower : FoundTowers)
	{
		ATowerBase* Tower = Cast<ATowerBase>(FoundTower);

		if (!IsValid(Tower)) continue;

		Tower->TryRepair(PlayerState);
	}

}

void UStructureManager::OnRestoreFullHPButtonPressed()
{
	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState)) return;

	if (!PlayerState->TrySpendGold(PlayerState->RestoreHPCost)) return;

	PlayerState->RestorePlayerFullHp();
}




