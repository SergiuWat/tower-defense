// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TowerRow.generated.h"

class ATowerBase;
class UButton;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTowerRowSelected, ATowerBase*, SelectedTower);

/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UTowerRow : public UUserWidget
{
	GENERATED_BODY()
	
public:

	void InitializeWithTower(ATowerBase* NewTower);

	UFUNCTION()
	void OnTowerClicked();

	FOnTowerRowSelected OnTowerSelected;


	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SelectTowerButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TowerNameText;

protected:
	virtual void NativeOnInitialized() override;

private:

	TWeakObjectPtr<ATowerBase> Tower;
};
