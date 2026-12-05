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

void ASpawnBase::SpawnEnemy()
{
	// calculate base on the weight of every type of enemy, gonna need to thing how to unlock new types of enemies base on the round number every 5 waves another type of enemy should be unlocked


	if (CurrentSkeliMeleeWeightSpawned <= MaxSkeliMeleeWeight)
	{
		FTransform SpawnTransform;
		SpawnTransform.SetLocation(GetActorLocation());
		SpawnTransform.SetRotation(FQuat(GetActorRotation() + FRotator(0.f, -90.f,0.f)));
		SpawnTransform.SetScale3D(FVector(1.f, 1.f, 1.f));

		checkf(IsValid(TypesOfEnemiesToSpawn[0]), TEXT("Enemy type is not valid"));
		if (ATWDEnemyCharacter* EnemySpawned = GetWorld()->SpawnActor<ATWDEnemyCharacter>(TypesOfEnemiesToSpawn[0], SpawnTransform))
		{
			CurrentSkeliMeleeWeightSpawned += SkeliMeleeWeight;
			OnEnemySpawnInTheWorld.Broadcast(EnemySpawned);
			UE_LOG(LogTemp, Warning, TEXT("Current SkeliMelee Weight Spawned: %f"), CurrentSkeliMeleeWeightSpawned);
		}
	}

}

void ASpawnBase::ActivateSpawn()
{
	SpawnerVFXComponent->Activate();
}

void ASpawnBase::DeactivateSpawn()
{
	SpawnerVFXComponent->Deactivate();
}

void ASpawnBase::StartSpawning(float MaxWeight)
{
	
	ActivateSpawn();

	WaveMaxWeight = MaxWeight;
	MaxSkeliMeleeWeight = MaxWeight * MaxWeightSkeliMeleeInfluence;
	MaxSkeliRangeWeight = MaxWeight * MaxWeightSkeliRangeInfluence;
	MaxGhostHealWeight = MaxWeight * MaxWeightGhostHealInfluence;

	GetWorld()->GetTimerManager().SetTimer(StartSpawnEnemiesTimerHandle, this, &ThisClass::SpawnEnemy, SpawnRate, true);
}
