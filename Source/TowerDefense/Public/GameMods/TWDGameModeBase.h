// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TWDGameModeBase.generated.h"


DECLARE_MULTICAST_DELEGATE(FOnWaveCountdownChanged);

UENUM(BlueprintType)
enum class EWaveState : uint8
{
	Preparation,
	WaveActive,
	Defeat
};

class AStoneOfLife;
class ASpawnBase;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API ATWDGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	virtual void StartPlay() override;

	UPROPERTY(EditAnywhere, Category = "Spawn Information")
	TArray<AActor*> TargetPointsForSpawner;

	FOnWaveCountdownChanged OnWaveCountdownChanged;

	void ActivateSpawner();
	void DeactivateSpawner();
	void HandleEnemyRemoved(AActor* Enemy);

	UPROPERTY(EditDefaultsOnly, Category = "Spawn Information")
	int32 SecondsBetweenWaves = 60;

	UPROPERTY(EditDefaultsOnly, Category = "Spawn Information")
	float MaxWeight = 20;

	// how much does the wave number influence the maximum numbers of enemies that can spawn
	UPROPERTY(EditDefaultsOnly, Category = "Spawn Information", meta = (ClampMin = "0", ClampMax = "1"))
	float WaveMaxWeightInfluence = 0.75f;

	UPROPERTY(EditDefaultsOnly, Category = "Spawn Information")
	TSubclassOf<ASpawnBase> SpawnerClass;

	UPROPERTY(EditDefaultsOnly, Category = "Spawn Information")
	int32 WaveNumber = 1;
private:

	UFUNCTION()
	void HandleStoneOfLifeDestruction();

	void HandleSpawnWave();

	UFUNCTION()
	void OnEnemySpawnInTheWorld(AActor* SpawnedActor);
	

	UFUNCTION()
	void UpdateUITimerFinished();

	bool AreSpawnersActive();
	void TryFinishWave();

	EWaveState WaveState = EWaveState::Preparation;

	UPROPERTY()
	TObjectPtr<AStoneOfLife> CachedStoneOfLife;

	UPROPERTY()
	TArray<ASpawnBase*> CachedSpawnwers;

	UPROPERTY()
	TArray<TWeakObjectPtr<AActor>> EnemiesInTheWorld;

	FTimerHandle UpdateUITimerHandle;

	int32 NextWaveSecondsPassed;


public:

	FORCEINLINE int32 GetWaveNumber() const { return WaveNumber; } 
	FORCEINLINE EWaveState GetWaveState() const { return WaveState; }
	FORCEINLINE int32 GetSecondsUntilNextWave() const { return FMath::Max(0, NextWaveSecondsPassed); }
};
