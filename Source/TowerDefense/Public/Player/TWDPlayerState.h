// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "TWDPlayerState.generated.h"


DECLARE_MULTICAST_DELEGATE_OneParam(FOnGoldChanged, int32);

class UTWDHealthSet;
class UTWDManaSet;
class UTWDLevelSet;
class UTWDPlayerStatsSet;
class UTWDAbilitySystemComponent;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API ATWDPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:
	ATWDPlayerState();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	FOnGoldChanged OnGoldChanged;

	UPROPERTY(EditDefaultsOnly, Category = "Gold")
	int32 RestoreHPCost = 30;

	void AddGold(int32 Amount);
	bool TrySpendGold(int32 Cost);
	void RestorePlayerFullHp();
	void GrantLevelReward(int32 OldLevel, int32 NewLevel);

	void AddStrengthPoints(int32 PointsToAdd);
	void AddVitalityPoints(int32 PointsToAdd);
	void AddIntelligencePoints(int32 PointsToAdd);

	bool AreTherePointsAvailableToSpend();


private:

	UPROPERTY(VisibleAnywhere, Category = "Abilities")
	TObjectPtr<UTWDAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UTWDHealthSet> HealthSet;

	UPROPERTY()
	TObjectPtr<UTWDManaSet> ManaSet;

	UPROPERTY()
	TObjectPtr<UTWDPlayerStatsSet> PlayerStatsSet;

	UPROPERTY()
	TObjectPtr<UTWDLevelSet> LevelSet;

	UPROPERTY(EditDefaultsOnly, Category = "Gold")
	int32 Gold = 0;

public:

	FORCEINLINE int32 GetGold() const { return Gold; }
};
