// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterOverlay.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "UI/TowerPanel.h"
#include "UI/StructureManager.h"
#include "Components/HorizontalBox.h"
#include "UI/AbilitySlot.h"

void UCharacterOverlay::NativeConstruct()
{
	Super::NativeConstruct();

	RefreshAbilitySlots();
	GetWorld()->GetTimerManager().SetTimer(AbilitySlotsTimerHandle, this, &UCharacterOverlay::RefreshAbilitySlots, 0.2f, true);
}

void UCharacterOverlay::NativeDestruct()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(AbilitySlotsTimerHandle);
	}

	Super::NativeDestruct();
}


void UCharacterOverlay::UpdateHealth(float Health, float MaxHealth)
{
	if (!IsValid(HealthBar) || MaxHealth <= 0) return;
	float HealthPercent = FMath::Clamp(Health / MaxHealth, 0, 1);

	FString Text = FString::Printf(TEXT("%.0f/%.0f"), Health, MaxHealth);
	HealthText->SetText(FText::FromString(Text));
	HealthBar->SetPercent(HealthPercent);

}

void UCharacterOverlay::UpdateMana(float Mana, float MaxMana)
{
	if (!IsValid(ManaBar) || MaxMana <= 0) return;
	float ManaPercent = FMath::Clamp(Mana / MaxMana, 0, 1);

	FString Text = FString::Printf(TEXT("%.0f/%.0f"), Mana, MaxMana);
	ManaText->SetText(FText::FromString(Text));
	ManaBar->SetPercent(ManaPercent);
}

void UCharacterOverlay::UpdateStamina(float Stamina, float MaxStamina)
{
	if (!IsValid(StaminaBar) || MaxStamina <= 0) return;
	float StaminaPercent = FMath::Clamp(Stamina / MaxStamina, 0, 1);

	FString Text = FString::Printf(TEXT("%.0f/%.0f"), Stamina, MaxStamina);
	StaminaText->SetText(FText::FromString(Text));
	StaminaBar->SetPercent(StaminaPercent);
}


void UCharacterOverlay::UpdateXp(float Xp, float MaxXp)
{
	if (!IsValid(XpBar) || MaxXp <= 0) return;
	float XpPercent = FMath::Clamp(Xp / MaxXp, 0, 1);

	FString Text = FString::Printf(TEXT("%.0f/%.0f"), Xp, MaxXp);
	XpText->SetText(FText::FromString(Text));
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

void UCharacterOverlay::UpdateWaveCountdownText(bool bShow, int32 WaveNumber, int32 SecondsRemaining)
{
	if (!IsValid(WaveCountdownText)) return;

	if (!bShow)
	{
		WaveCountdownText->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	const int32 Minutes = SecondsRemaining / 60;
	const int32 Seconds = SecondsRemaining % 60;
	const FString Message = FString::Printf(TEXT("Round %d starts in %d:%02d"), WaveNumber, Minutes, Seconds);

	WaveCountdownText->SetText(FText::FromString(Message));
	WaveCountdownText->SetVisibility(ESlateVisibility::Visible);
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

void UCharacterOverlay::RefreshAbilitySlots()
{
	if (!IsValid(AbilitySlotsBox)) return;

	for (int32 Index = 0; Index < AbilitySlotsBox->GetChildrenCount(); ++Index)
	{
		UAbilitySlot* AbilitySlot = Cast<UAbilitySlot>(AbilitySlotsBox->GetChildAt(Index));
		if (IsValid(AbilitySlot))
		{
			AbilitySlot->RefreshSlot();
		}
	}
}



