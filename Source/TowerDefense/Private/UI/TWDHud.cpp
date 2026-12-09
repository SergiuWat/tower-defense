// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/TWDHud.h"
#include "Blueprint/UserWidget.h"
#include "UI/CharacterOverlay.h"
#include "AbilitySystem/TWDAbilitySystemComponent.h"
#include "Character/TWDPlayerCharacter.h"
#include "AbilitySystem/AttributeSets/TWDHealthSet.h"
#include "AbilitySystem/AttributeSets/TWDManaSet.h"
#include "AbilitySystem/AttributeSets/TWDLevelSet.h"
#include "Player/TWDPlayerState.h"
#include "UI/TWDHud.h"
#include "Towers/TowerBase.h"
#include "Towers/StoneOfLife.h"
#include "Player/TWDPlayerController.h"
#include "UI/PlayerStats.h"
#include "AbilitySystem/AttributeSets/TWDStaminaSet.h"
#include "GameMods/TWDGameModeBase.h"

void ATWDHud::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PlayerController = GetOwningPlayerController();
	if (PlayerController && CharacterOverlayClass)
	{
		CharacterOverlay = CreateWidget<UCharacterOverlay>(PlayerController, CharacterOverlayClass);
		if (CharacterOverlay)
		{
			TryInitializeOverlay();
			CharacterOverlay->AddToViewport();
		}	
	}

	if (ATWDGameModeBase* GameMode = GetWorld()->GetAuthGameMode<ATWDGameModeBase>())
	{
		GameMode->OnWaveCountdownChanged.AddUObject(this, &ATWDHud::RefreshWaveCountdown);
		RefreshWaveCountdown();
	}
}

void ATWDHud::TryInitializeOverlay()
{
	if (!IsValid(CharacterOverlay)) return;
	
	APlayerController* PlayerController = GetOwningPlayerController();

	if (!IsValid(PlayerController)) return;

	ATWDPlayerCharacter* PlayerCharacter = Cast<ATWDPlayerCharacter>(PlayerController->GetPawn());

	if(!IsValid(PlayerCharacter)) return;

	ASC = IsValid(ASC) ? ASC.Get() : Cast<UTWDAbilitySystemComponent>(PlayerCharacter->GetAbilitySystemComponent());

	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(PlayerCharacter->GetPlayerState());

	if (!IsValid(ASC) || !IsValid(PlayerState)) return;
	if (!ASC->GetSet<UTWDHealthSet>()) return;

	bool bAreHandlesValid = HealthChangedHandle.IsValid() &&
							MaxHealthChangedHandle.IsValid() &&
							ManaChangedHandle.IsValid() &&
							MaxManaChangedHandle.IsValid() &&
							XpChangedHandle.IsValid() &&
							MaxXpChangedHandle.IsValid() &&
							LevelChangedHandle.IsValid() &&
							GoldChangedHandle.IsValid() &&
							StaminaChangedHandle.IsValid() &&
							MaxStaminaChangedHandle.IsValid();

	if (bAreHandlesValid)
	{
		RefreshHUD();
		return;
	}

	HealthChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UTWDHealthSet::GetHealthAttribute()).AddUObject(this, &ATWDHud::HandleHealthChange);
	MaxHealthChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UTWDHealthSet::GetMaxHealthAttribute()).AddUObject(this, &ATWDHud::HandleHealthChange);

	ManaChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UTWDManaSet::GetManaAttribute()).AddUObject(this, &ATWDHud::HandleManaChange);
	MaxManaChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UTWDManaSet::GetMaxManaAttribute()).AddUObject(this, &ATWDHud::HandleManaChange);

	StaminaChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UTWDStaminaSet::GetStaminaAttribute()).AddUObject(this, &ATWDHud::HandleStaminaChange);
	MaxStaminaChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UTWDStaminaSet::GetMaxStaminaAttribute()).AddUObject(this, &ATWDHud::HandleStaminaChange);

	XpChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UTWDLevelSet::GetXpAttribute()).AddUObject(this, &ATWDHud::HandleXpChange);
	MaxXpChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UTWDLevelSet::GetMaxXpAttribute()).AddUObject(this, &ATWDHud::HandleXpChange);
	LevelChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UTWDLevelSet::GetCurrentLevelAttribute()).AddUObject(this, &ATWDHud::HandleLevelChange);

	GoldChangedHandle = PlayerState->OnGoldChanged.AddUObject(this, &ATWDHud::HandleGoldChange);
	
	RefreshHUD();
}

void ATWDHud::OpenInteractionWindow(bool bShowInteractionWindow)
{
	ATWDPlayerController* PlayerController = Cast<ATWDPlayerController>(GetOwningPlayerController());

	if (!IsValid(PlayerController) || !IsValid(CharacterOverlay)) return;

	if (IsPlayerStatsOpen()) return;

	if (!bShowInteractionWindow)
	{
		CharacterOverlay->HideTowerPanel();
		CharacterOverlay->HideStructureManager();
		PlayerController->SetInputMode(FInputModeGameOnly());
		PlayerController->SetShowMouseCursor(false);
		PlayerController->SetIgnoreLookInput(false);
		PlayerController->bIsInteractionWindowOpened = false;

		return;
	}

	if (!IsValid(StructureType) || !CanInteractWithStructures()) return;

	if (ATowerBase* Tower = Cast<ATowerBase>(StructureType))
	{
	
		CharacterOverlay->ShowTowerPanel(Tower);
	}
	else if (Cast<AStoneOfLife>(StructureType))
	{
		CharacterOverlay->ShowStructureManager();
	}
	else 
	{
		return;
	}

	PlayerController->SetInputMode(FInputModeGameAndUI());
	PlayerController->SetShowMouseCursor(true);
	PlayerController->SetIgnoreLookInput(true);
	PlayerController->bIsInteractionWindowOpened = true;

}

void ATWDHud::ShowInteractionText(bool bShowInteractionText)
{

	CharacterOverlay->ShowInteractionText(bShowInteractionText && CanInteractWithStructures());

	//if (!bShowInteractionText)
	//{
	//	CharacterOverlay->HideTowerPanel();
	//	return;
	//}

}

bool ATWDHud::CanInteractWithStructures()
{
	const ATWDGameModeBase* GameMode = GetWorld()->GetAuthGameMode<ATWDGameModeBase>();
	return IsValid(GameMode) && GameMode->GetWaveState() == EWaveState::Preparation;
}

void ATWDHud::TogglePlayerStats()
{
	ATWDPlayerController* PlayerController = Cast<ATWDPlayerController>(GetOwningPlayerController());

	if (!IsValid(PlayerController) || !IsValid(CharacterOverlay)) return;

	UPlayerStats* Stats = CharacterOverlay->PlayerStats;

	if (!IsValid(Stats)) return;

	if (IsPlayerStatsOpen())
	{
		Stats->SetVisibility(ESlateVisibility::Collapsed);
		PlayerController->SetInputMode(FInputModeGameOnly());
		PlayerController->SetShowMouseCursor(false);
		PlayerController->SetIgnoreLookInput(false);
		return;
	}

	if (PlayerController->bIsInteractionWindowOpened) return;

	Stats->UpdateStats();
	Stats->SetVisibility(ESlateVisibility::Visible);
	PlayerController->SetInputMode(FInputModeGameAndUI());
	PlayerController->SetShowMouseCursor(true);
	PlayerController->SetIgnoreLookInput(true);
}

bool ATWDHud::IsPlayerStatsOpen()
{
	return IsValid(CharacterOverlay) && IsValid(CharacterOverlay->PlayerStats) && CharacterOverlay->PlayerStats->GetVisibility() == ESlateVisibility::Visible;
}

void ATWDHud::HandleHealthChange(const FOnAttributeChangeData& Data)
{
	RefreshHealth();
}

void ATWDHud::HandleManaChange(const FOnAttributeChangeData& Data)
{
	RefreshMana();
}

void ATWDHud::HandleStaminaChange(const FOnAttributeChangeData& Data)
{
	RefreshStamina();
}

void ATWDHud::HandleXpChange(const FOnAttributeChangeData& Data)
{
	RefreshXp();
}

void ATWDHud::HandleLevelChange(const FOnAttributeChangeData& Data)
{
	RefreshLevel();
}

void ATWDHud::HandleGoldChange(int32 NewGold)
{
	if (IsValid(CharacterOverlay))
	{
		CharacterOverlay->UpdateGoldText(NewGold);
	}
}

void ATWDHud::RefreshHUD()
{
	RefreshHealth();
	RefreshMana();
	RefreshStamina();
	RefreshXp();
	RefreshLevel();
	RefreshGold();
}

void ATWDHud::RefreshHealth()
{
	if (!IsValid(ASC) || !IsValid(CharacterOverlay)) return;

	const UTWDHealthSet* HealthSet = ASC->GetSet<UTWDHealthSet>();
	if (!IsValid(HealthSet)) return;

	CharacterOverlay->UpdateHealth(HealthSet->GetHealth(), HealthSet->GetMaxHealth());
}

void ATWDHud::RefreshMana()
{

	if (!IsValid(ASC) || !IsValid(CharacterOverlay)) return;

	const UTWDManaSet* ManaSet = ASC->GetSet<UTWDManaSet>();
	if (!IsValid(ManaSet)) return;

	CharacterOverlay->UpdateMana(ManaSet->GetMana(), ManaSet->GetMaxMana());
}

void ATWDHud::RefreshStamina()
{

	if (!IsValid(ASC) || !IsValid(CharacterOverlay)) return;

	const UTWDStaminaSet* StaminaSet = ASC->GetSet<UTWDStaminaSet>();
	if (!IsValid(StaminaSet)) return;

	CharacterOverlay->UpdateStamina(StaminaSet->GetStamina(), StaminaSet->GetMaxStamina());
}

void ATWDHud::RefreshXp()
{

	if (!IsValid(ASC) || !IsValid(CharacterOverlay)) return;

	const UTWDLevelSet* LevelSet = ASC->GetSet<UTWDLevelSet>();
	if (!IsValid(LevelSet)) return;

	CharacterOverlay->UpdateXp(LevelSet->GetXp(), LevelSet->GetMaxXp());
}

void ATWDHud::RefreshLevel()
{
	if (!IsValid(ASC) || !IsValid(CharacterOverlay)) return;

	const UTWDLevelSet* LevelSet = ASC->GetSet<UTWDLevelSet>();
	if (!IsValid(LevelSet)) return;

	CharacterOverlay->UpdateLevelText(LevelSet->GetCurrentLevel());
}

void ATWDHud::RefreshGold()
{

	APlayerController* PC = GetOwningPlayerController();

	if (!IsValid(PC)) return;

	ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(PC->PlayerState);

	if (!IsValid(PlayerState)) return;

	CharacterOverlay->UpdateGoldText(PlayerState->GetGold());
}

void ATWDHud::RefreshWaveCountdown()
{
	const ATWDGameModeBase* GameMode = GetWorld()->GetAuthGameMode<ATWDGameModeBase>();
	if (!IsValid(GameMode) || !IsValid(CharacterOverlay)) return;

	const bool bIsWavePreparation = GameMode->GetWaveState() == EWaveState::Preparation;
	CharacterOverlay->UpdateWaveCountdownText(bIsWavePreparation, GameMode->GetWaveNumber(), GameMode->GetSecondsUntilNextWave());

	CharacterOverlay->ShowInteractionText(bIsWavePreparation && IsValid(StructureType));


	// this will handle if the player has the interaction open when the wave starting so we will close it
	ATWDPlayerController* PlayerController = Cast<ATWDPlayerController>(GetOwningPlayerController());
	if (!bIsWavePreparation && IsValid(PlayerController) && PlayerController->bIsInteractionWindowOpened)
	{
		OpenInteractionWindow(false);
	}
}

