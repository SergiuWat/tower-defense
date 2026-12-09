// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpawnBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemySpawnInTheWorld, AActor*, SpawnedActor);
DECLARE_MULTICAST_DELEGATE(FOnSpawningFinished);

class UNiagaraComponent;
class UNiagaraSystem;
class ATWDEnemyCharacter;

UCLASS()
class TOWERDEFENSE_API ASpawnBase : public AActor
{
	GENERATED_BODY()
	
public:	
	ASpawnBase();

	//virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditDefaultsOnly, Category = "Spawn Information")
	TObjectPtr<UNiagaraSystem> SpawnerVFX;

	UPROPERTY(EditAnywhere, Category = "Spawn Information")
	TArray<TSubclassOf<ATWDEnemyCharacter>> TypesOfEnemiesToSpawn;

	FOnSpawningFinished OnSpawningFinished;

	//
	// individual enemy weight (these should be added in the enemy class but put them in here because its easier to edit them)
	//

	UPROPERTY(EditAnywhere, Category = "Spawn Information")
	float SkeliMeleeWeight = 0.7f;

	UPROPERTY(EditAnywhere, Category = "Spawn Information", meta = (ClampMin = "0", ClampMax = "1"))
	float SkeliRangeWeight = 1.f;

	UPROPERTY(EditAnywhere, Category = "Spawn Information")
	float GhostHealWeight = 1.5;


	//
	// max weight pe enemy type
	//

	UPROPERTY(EditAnywhere, Category = "Spawn Information")
	float MaxSkeliMeleeWeight;
	
	UPROPERTY(EditAnywhere, Category = "Spawn Information")
	float MaxSkeliRangeWeight;	

	UPROPERTY(EditAnywhere, Category = "Spawn Information")
	float MaxGhostHealWeight;


	//
	// max weight influence pe enemy type
	//

	UPROPERTY(EditAnywhere, Category = "Spawn Information", meta = (ClampMin = "0", ClampMax = "1"))
	float MaxWeightSkeliMeleeInfluence = 0.5f;

	UPROPERTY(EditAnywhere, Category = "Spawn Information", meta = (ClampMin = "0", ClampMax = "1"))
	float MaxWeightSkeliRangeInfluence = 0.3f;

	UPROPERTY(EditAnywhere, Category = "Spawn Information", meta = (ClampMin = "0", ClampMax = "1"))
	float MaxWeightGhostHealInfluence = 0.2f;

	UPROPERTY(EditAnywhere, Category = "Spawn Information")
	float WaveMaxWeight;

	UPROPERTY(EditAnywhere, Category = "Spawn Information")
	float SpawnRate = 0.2f;

	// how much does the wave number influence the maximum numbers of enemies that can spawn
	UPROPERTY(EditAnywhere, Category = "Spawn Information", meta = (ClampMin = "0", ClampMax = "1"))
	float WaveMaxWeightInfluence;

	FOnEnemySpawnInTheWorld OnEnemySpawnInTheWorld;

	void ActivateSpawn();
	void DeactivateSpawn();

	void StartSpawning(float MaxWeight, int32 WaveNumber);

protected:

	virtual void BeginPlay() override;

private:	

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UNiagaraComponent> SpawnerVFXComponent;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> SceneComponent;

	UPROPERTY()
	TArray<TSubclassOf<ATWDEnemyCharacter>> EnemiesToSpawnList;

	void BuildWaveEnemyList();

	int32 CurrentWaveNumber;

	FTimerHandle StartSpawnEnemiesTimerHandle;

	bool bIsSpawnerActiv = false;

	UFUNCTION()
	void SpawnEnemy();

	float CurrentSkeliMeleeWeightSpawned;
	float CurrentSkeliRangeWeightSpawned;
	float CurrentGhostHealWeightSpawned;

public:
	FORCEINLINE bool GetIsSpawnerActive() const { return bIsSpawnerActiv; }
};
