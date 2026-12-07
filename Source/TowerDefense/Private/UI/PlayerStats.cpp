// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/PlayerStats.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Player/TWDPlayerState.h"
#include "AbilitySystem/AttributeSets/TWDPlayerStatsSet.h"
#include "AbilitySystemComponent.h"
void UPlayerStats::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(AddStrengthButton) && IsValid(AddVitalityButton) && IsValid(AddIntelligenceButton))
	{
		AddStrengthButton->OnClicked.AddDynamic(this, &UPlayerStats::OnAddStrengthButtonPressed);
		AddVitalityButton->OnClicked.AddDynamic(this, &UPlayerStats::OnAddVitalityButtonPressed);
		AddIntelligenceButton->OnClicked.AddDynamic(this, &UPlayerStats::OnAddIntelligenceButtonPressed);
	}

}


void UPlayerStats::UpdateStats()
{
	UpdateStatsPointsText();
	UpdateStrengthPointsText();
	UpdateVitalityPointsText();
	UpdateIntelligencePointsText();
	UpdateButtonsState();
}

void UPlayerStats::UpdateStatsPointsText()
{
	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState) || !IsValid(StatsPointsText)) return;

	UAbilitySystemComponent* ASC = PlayerState->GetAbilitySystemComponent();

	if (!IsValid(ASC)) return;

	const UTWDPlayerStatsSet* PlayerStatsSet = ASC->GetSet<UTWDPlayerStatsSet>();

	if (!IsValid(PlayerStatsSet)) return;

	FString PointsText = FString::Printf(TEXT("Stats Points: %.0f"), PlayerStatsSet->GetStatsPointsToSpend());
	StatsPointsText->SetText(FText::FromString(PointsText));
}

void UPlayerStats::UpdateStrengthPointsText()
{
	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState) || !IsValid(StrengthPointsText)) return;

	UAbilitySystemComponent* ASC = PlayerState->GetAbilitySystemComponent();

	if (!IsValid(ASC)) return;

	const UTWDPlayerStatsSet* PlayerStatsSet = ASC->GetSet<UTWDPlayerStatsSet>();

	if (!IsValid(PlayerStatsSet)) return;

	FString StrengthText = FString::Printf(TEXT("Strength: %.0f"), PlayerStatsSet->GetStrength());
	StrengthPointsText->SetText(FText::FromString(StrengthText));
}

void UPlayerStats::UpdateVitalityPointsText()
{
	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState) || !IsValid(VitalityPointsText)) return;

	UAbilitySystemComponent* ASC = PlayerState->GetAbilitySystemComponent();

	if (!IsValid(ASC)) return;

	const UTWDPlayerStatsSet* PlayerStatsSet = ASC->GetSet<UTWDPlayerStatsSet>();

	if (!IsValid(PlayerStatsSet)) return;

	FString VitalityText = FString::Printf(TEXT("Vitality: %.0f"), PlayerStatsSet->GetVitality());
	VitalityPointsText->SetText(FText::FromString(VitalityText));
}

void UPlayerStats::UpdateIntelligencePointsText()
{
	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState) || !IsValid(IntelligencePointsText)) return;

	UAbilitySystemComponent* ASC = PlayerState->GetAbilitySystemComponent();

	if (!IsValid(ASC)) return;

	const UTWDPlayerStatsSet* PlayerStatsSet = ASC->GetSet<UTWDPlayerStatsSet>();

	if (!IsValid(PlayerStatsSet)) return;

	FString IntelligenceText = FString::Printf(TEXT("Intelligence: %.0f"), PlayerStatsSet->GetIntelligence());
	IntelligencePointsText->SetText(FText::FromString(IntelligenceText));
}

void UPlayerStats::OnAddStrengthButtonPressed()
{
	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState)) return;
	
	// this should be done through a Gameplay Effect 
	PlayerState->AddStrengthPoints(1);

	UpdateStatsPointsText();
	UpdateStrengthPointsText();
	UpdateButtonsState();
}

void UPlayerStats::OnAddVitalityButtonPressed()
{
	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState)) return;

	// this should be done through a Gameplay Effect 
	PlayerState->AddVitalityPoints(1);

	UpdateStatsPointsText();
	UpdateVitalityPointsText();
	UpdateButtonsState();
}

void UPlayerStats::OnAddIntelligenceButtonPressed()
{
	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState)) return;

	// this should be done through a Gameplay Effect 
	PlayerState->AddIntelligencePoints(1);

	UpdateStatsPointsText();
	UpdateIntelligencePointsText();
	UpdateButtonsState();
}

void UPlayerStats::UpdateButtonsState()
{
	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());
	if (!IsValid(PlayerState)) return;

	if (PlayerState->AreTherePointsAvailableToSpend())
	{
		AddStrengthButton->SetIsEnabled(true);
		AddVitalityButton->SetIsEnabled(true);
		AddIntelligenceButton->SetIsEnabled(true);

		return;
	}

	AddStrengthButton->SetIsEnabled(false);
	AddVitalityButton->SetIsEnabled(false);
	AddIntelligenceButton->SetIsEnabled(false);
}
