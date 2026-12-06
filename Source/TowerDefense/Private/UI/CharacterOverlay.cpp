// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterOverlay.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "UI/TowerPanel.h"
#include "UI/StructureManager.h"

void UCharacterOverlay::UpdateHealth(float Health, float MaxHealth)
{
	if (!IsValid(HealthBar) || MaxHealth <= 0) return;
	float HealthPercent = FMath::Clamp(Health / MaxHealth, 0, 1);
	HealthBar->SetPercent(HealthPercent);

}

void UCharacterOverlay::UpdateMana(float Mana, float MaxMana)
{
	if (!IsValid(ManaBar) || MaxMana <= 0) return;
	float ManaPercent = FMath::Clamp(Mana / MaxMana, 0, 1);
	ManaBar->SetPercent(ManaPercent);
}

void UCharacterOverlay::UpdateXp(float Xp, float MaxXp)
{
	if (!IsValid(XpBar) || MaxXp <= 0) return;
	float XpPercent = FMath::Clamp(Xp / MaxXp, 0, 1);
	XpBar->SetPercent(XpPercent);
}

void UCharacterOverlay::UpdateLevelText(float CurrentLevel)
{
	if (!IsValid(LevelText)) return;
	FString TextLevel = FString::Printf(TEXT("Level: %.0f"), CurrentLevel);
	LevelText->SetText(FText::FromString(TextLevel));
}

void UCharacterOverlay::UpdateGoldText(int32 CurrentGold)
{
	if (!IsValid(GoldText)) return;
	FString TextGold = FString::Printf(TEXT("%d"), CurrentGold);
	GoldText->SetText(FText::FromString(TextGold));
}

void UCharacterOverlay::ShowInteractionText(bool bShowText)
{	
	InteractionText->SetVisibility(bShowText ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
}

void UCharacterOverlay::ShowTowerPanel(ATowerBase* SelectedTower)
{
	TowerPanel->ActivateTowerPanel(SelectedTower);
}

void UCharacterOverlay::ShowStructureManager()
{
	if (IsValid(StructureManager) && IsValid(TowerPanel))
	{
		StructureManager->OpenManagerWindow(TowerPanel);
	}
}

void UCharacterOverlay::HideStructureManager()
{
	if (IsValid(StructureManager))
	{
		StructureManager->SetVisibility(ESlateVisibility::Collapsed);
	}

	HideTowerPanel();
}

void UCharacterOverlay::HideTowerPanel()
{
	TowerPanel->DezactivateTowerPanel();
}
