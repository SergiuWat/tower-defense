// Fill out your copyright notice in the Description page of Project Settings.


#include "Spawner/SpawnBase.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Character/TWDEnemyCharacter.h"

// Sets default values
ASpawnBase::ASpawnBase()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneComponent = CreateDefaultSubobject<USceneComponent>("Root");
	SetRootComponent(SceneComponent);

	SpawnerVFXComponent = CreateDefaultSubobject<UNiagaraComponent>("Globe Niagara Component");
	SpawnerVFXComponent->SetupAttachment(GetRootComponent());
	SpawnerVFXComponent->SetAutoActivate(false);
}

void ASpawnBase::BeginPlay()
{
	Super::BeginPlay();

	if (IsValid(SpawnerVFX))
	{
		SpawnerVFXComponent->SetAsset(SpawnerVFX);
	}
}

void ASpawnBase::BuildWaveEnemyList()
{

	EnemiesToSpawnList.Reset();

	const int32 UnlockedTypes = FMath::Clamp(1 + CurrentWaveNumber / 5, 1, TypesOfEnemiesToSpawn.Num());
	const float Costs[] = { SkeliMeleeWeight, SkeliRangeWeight, GhostHealWeight };
	const float EachEnemyTypeShare[] = { MaxSkeliMeleeWeight, MaxSkeliRangeWeight, MaxGhostHealWeight };
	float CurrentEnemyTypeWeightSpawned[] = { CurrentSkeliMeleeWeightSpawned , CurrentSkeliRangeWeightSpawned, CurrentGhostHealWeightSpawned };

	for (int i = 0; i < UnlockedTypes; i++)
	{
		float CurrentWeight = CurrentEnemyTypeWeightSpawned[i];

		while ((CurrentWeight + Costs[i]) <= EachEnemyTypeShare[i])
		{
			EnemiesToSpawnList.Add(TypesOfEnemiesToSpawn[i]);
			CurrentWeight += Costs[i];
			//UE_LOG(LogTemp, Warning, TEXT("Current SkeliMelee Weight Spawned: %f"), CurrentWeight);
		}
	}

	const int32 NumSuffles = EnemiesToSpawnList.Num() - 1;

	for (int32 i = 0; i < NumSuffles; i++)
	{
		int32 SwapIdx = FMath::RandRange(i, NumSuffles);
		EnemiesToSpawnList.Swap(i, SwapIdx);
	}
}

void ASpawnBase::SpawnEnemy()
{
	// calculate base on the weight of every type of enemy, gonna need to think how to unlock new types of enemies based on the round number every 5 waves another type of enemy should be unlockedif (ATWDEnemyCharacter* EnemySpawned = GetWorld()->SpawnActor<ATWDEnemyCharacter>(TypesOfEnemiesToSpawn[0], SpawnTransform))
	
	if (EnemiesToSpawnList.IsEmpty())
	{
		DeactivateSpawn();
		return;
	}

	FTransform SpawnTransform;
	SpawnTransform.SetLocation(GetActorLocation());
	SpawnTransform.SetRotation(FQuat(GetActorRotation() + FRotator(0.f, -90.f, 0.f)));
	SpawnTransform.SetScale3D(FVector(1.f, 1.f, 1.f));

	if (ATWDEnemyCharacter* EnemySpawned = GetWorld()->SpawnActor<ATWDEnemyCharacter>(EnemiesToSpawnList.Pop(), SpawnTransform))
	{
		OnEnemySpawnInTheWorld.Broadcast(EnemySpawned);
	}
}

void ASpawnBase::ActivateSpawn()
{
	SpawnerVFXComponent->Activate();
}

void ASpawnBase::DeactivateSpawn()
{
	SpawnerVFXComponent->Deactivate();
	GetWorld()->GetTimerManager().ClearTimer(StartSpawnEnemiesTimerHandle);
	bIsSpawnerActiv = false;
	OnSpawningFinished.Broadcast();
}

void ASpawnBase::StartSpawning(float MaxWeight, int32 WaveNumber)
{
	
	bIsSpawnerActiv = true;
	CurrentSkeliMeleeWeightSpawned = 0.f;
	CurrentSkeliRangeWeightSpawned = 0.f;
	CurrentGhostHealWeightSpawned = 0.f;

	CurrentWaveNumber = WaveNumber;
	WaveMaxWeight = MaxWeight;
	MaxSkeliMeleeWeight = MaxWeight * MaxWeightSkeliMeleeInfluence;
	MaxSkeliRangeWeight = MaxWeight * MaxWeightSkeliRangeInfluence;
	MaxGhostHealWeight = MaxWeight * MaxWeightGhostHealInfluence;

	BuildWaveEnemyList();
	UE_LOG(LogTemp, Warning, TEXT("Enemies Spawned: %d"), EnemiesToSpawnList.Num());
	ActivateSpawn();
	GetWorld()->GetTimerManager().SetTimer(StartSpawnEnemiesTimerHandle, this, &ThisClass::SpawnEnemy, SpawnRate, true);
}
