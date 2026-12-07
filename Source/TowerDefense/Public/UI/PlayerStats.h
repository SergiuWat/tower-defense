// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerStats.generated.h"

class UButton;
class UTextBlock;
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

	void UpdateStats();

	void UpdateStatsPointsText();
	void UpdateStrengthPointsText();
	void UpdateVitalityPointsText();
	void UpdateIntelligencePointsText();

	UFUNCTION()
	void OnAddStrengthButtonPressed();

	UFUNCTION()
	void OnAddVitalityButtonPressed();

	UFUNCTION()
	void OnAddIntelligenceButtonPressed();

	void UpdateButtonsState();

protected:
	virtual void NativeOnInitialized() override;
	
};
