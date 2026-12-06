// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/TowerRow.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Towers/TowerBase.h"

void UTowerRow::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(SelectTowerButton))
	{
		SelectTowerButton->OnClicked.AddDynamic(this, &UTowerRow::OnTowerClicked);
	}
}

void UTowerRow::InitializeWithTower(ATowerBase* NewTower)
{
	Tower = NewTower;

	if (Tower.IsValid() && IsValid(TowerNameText))
	{
		TowerNameText->SetText(FText::FromString(Tower->TowerName));
	}
}

void UTowerRow::OnTowerClicked()
{
	if (Tower.IsValid())
	{
		OnTowerSelected.Broadcast(Tower.Get());
	}
}