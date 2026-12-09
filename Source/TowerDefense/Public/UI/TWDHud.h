// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "TWDHud.generated.h"

class UCharacterOverlay;
class UTWDAbilitySystemComponent;
struct FOnAttributeChangeData;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API ATWDHud : public AHUD
{
	GENERATED_BODY()

public:


	virtual void BeginPlay() override;

	UPROPERTY()
	TObjectPtr<UTWDAbilitySystemComponent> ASC;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> CharacterOverlayClass;

	UPROPERTY()
	TObjectPtr<UCharacterOverlay> CharacterOverlay;

	void TryInitializeOverlay();
	
	void OpenInteractionWindow(bool bShowInteractionWindow);
	void ShowInteractionText(bool bShowInteractionText);

	bool CanInteractWithStructures();

	void TogglePlayerStats();
	bool IsPlayerStatsOpen();

	void HandleHealthChange(const FOnAttributeChangeData& Data);
	void HandleManaChange(const FOnAttributeChangeData& Data);
	void HandleStaminaChange(const FOnAttributeChangeData& Data);
	void HandleXpChange(const FOnAttributeChangeData& Data);
	void HandleLevelChange(const FOnAttributeChangeData& Data);

	UFUNCTION()
	void HandleGoldChange(int32 NewGold);

	void RefreshHUD();

	void RefreshHealth();
	void RefreshMana();
	void RefreshStamina();
	void RefreshXp();
	void RefreshLevel();
	void RefreshGold();
	void RefreshWaveCountdown();


	//
	// Delegate Handles
	//

	FDelegateHandle HealthChangedHandle;
	FDelegateHandle MaxHealthChangedHandle;

	FDelegateHandle ManaChangedHandle;
	FDelegateHandle MaxManaChangedHandle;

	FDelegateHandle StaminaChangedHandle;
	FDelegateHandle MaxStaminaChangedHandle;

	FDelegateHandle XpChangedHandle;
	FDelegateHandle MaxXpChangedHandle;

	FDelegateHandle LevelChangedHandle;

	FDelegateHandle GoldChangedHandle;

private:

	UPROPERTY()
	TObjectPtr<AActor> StructureType;



public:

	FORCEINLINE void SetStructure(AActor* NewStructure) { StructureType = NewStructure; }
};
