// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayAbilitySpec.h"
#include "AbilitySlot.generated.h"


class UTextBlock;
class UImage;
class UGameplayEffect;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UAbilitySlot : public UUserWidget
{
	GENERATED_BODY()

public:

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> AbilityIconImage;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SlotKeyText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ManaCostText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CooldownText;

	UPROPERTY(EditAnywhere, Category = "Ability Bar", meta = (ClampMin = "0", ClampMax = "3"))
	int32 SlotIndex = 0;

	void RefreshSlot();

protected:
	virtual void NativeConstruct() override;

private:
	void ShowEmptySlot();
	void UpdateManaCostText(const UGameplayEffect* CostEffect, int32 AbilityLevel);
	void UpdateCooldownText(float SecondsRemaining);

	FGameplayAbilitySpecHandle DisplayedHandle;
};
