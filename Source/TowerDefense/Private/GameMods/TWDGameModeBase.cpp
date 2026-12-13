// Fill out your copyright notice in the Description page of Project Settings.


#include "GameMods/TWDGameModeBase.h"
#include "Towers/StoneOfLife.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/TargetPoint.h"
#include "Spawner/SpawnBase.h"
#include "Player/TWDPlayerController.h"

void ATWDGameModeBase::StartPlay()
{

	CachedStoneOfLife = Cast<AStoneOfLife>(UGameplayStatics::GetActorOfClass(this, AStoneOfLife::StaticClass()));

	if (IsValid(CachedStoneOfLife))
	{
		CachedStoneOfLife->OnStoneOfLifeDestroyed.AddUniqueDynamic(this, &ATWDGameModeBase::HandleStoneOfLifeDestruction);
	}

	UGameplayStatics::GetAllActorsOfClass(this, ATargetPoint::StaticClass(), TargetPointsForSpawner);

	checkf(!TargetPointsForSpawner.IsEmpty(), TEXT("No valid Target Points"));
	
	for (const AActor* TargetPoint : TargetPointsForSpawner)
	{
		FTransform SpawnTransform;
		SpawnTransform.SetLocation(TargetPoint->GetActorLocation());
		SpawnTransform.SetRotation(FQuat(TargetPoint->GetActorRotation()));
		SpawnTransform.SetScale3D(FVector(1.f, 1.f, 1.f));

		ASpawnBase* Spawner = GetWorld()->SpawnActor<ASpawnBase>(SpawnerClass, SpawnTransform);

		if (!IsValid(Spawner)) continue;

		//Spawner->ActivateSpawn();
		Spawner->OnEnemySpawnInTheWorld.AddUniqueDynamic(this, &ATWDGameModeBase::OnEnemySpawnInTheWorld);

		// here we handle when the player kills the enemy befoare the spawner gets to deactivate
		Spawner->OnSpawningFinished.AddUObject(this, &ATWDGameModeBase::TryFinishWave);
		CachedSpawnwers.AddUnique(Spawner);		
	}

	NextWaveSecondsPassed = SecondsBetweenWaves;

	GetWorld()->GetTimerManager().SetTimer(UpdateUITimerHandle, this, &ATWDGameModeBase::UpdateUITimerFinished, 1.f, true);
	 
	Super::StartPlay();
}

void ATWDGameModeBase::HandleEnemyRemoved(AActor* Enemy)
{
	if (!IsValid(Enemy)) return;

	if (!EnemiesInTheWorld.IsEmpty())
	{
		EnemiesInTheWorld.Remove(Enemy);
		UE_LOG(LogTemp, Warning, TEXT("Enemies Alive: %d"), EnemiesInTheWorld.Num());
	}

	TryFinishWave();
}

void ATWDGameModeBase::HandleStoneOfLifeDestruction()
{
	UE_LOG(LogTemp, Warning, TEXT("Stone of Life destroyed - defeat"));

	WaveState = EWaveState::Defeat;

	for (int i = 0; i < CachedSpawnwers.Num(); i++)
	{
		CachedSpawnwers[i]->DeactivateSpawn();
	}

	GetWorldTimerManager().ClearTimer(UpdateUITimerHandle);
	OnWaveCountdownChanged.Broadcast();
}

void ATWDGameModeBase::HandleSpawnWave()
{
	UE_LOG(LogTemp, Warning, TEXT("Wave Spawned"));

	GetWorld()->GetTimerManager().ClearTimer(UpdateUITimerHandle);

	const int32 UnlockedPortals = FMath::Clamp(1 + WaveNumber / 5, 1, CachedSpawnwers.Num());

	WaveState = EWaveState::WaveActive;

	// we call it here so we can hide the text countdown
	OnWaveCountdownChanged.Broadcast();

	MaxWeight = MaxWeight + (WaveNumber * WaveMaxWeightInfluence);

	for (int i = 0; i < UnlockedPortals; i++) 
	{
		CachedSpawnwers[i]->StartSpawning(MaxWeight / UnlockedPortals, WaveNumber);
	}
	//CachedSpawnwers[1]->StartSpawning(MaxWeight, WaveNumber);


}

void ATWDGameModeBase::OnEnemySpawnInTheWorld(AActor* SpawnedActor)
{
	if (!IsValid(SpawnedActor)) return;

	EnemiesInTheWorld.AddUnique(SpawnedActor);
}

void ATWDGameModeBase::UpdateUITimerFinished()
{
	NextWaveSecondsPassed--;
	UE_LOG(LogTemp, Warning, TEXT("Seconde Until Next Wave: %d"), NextWaveSecondsPassed);

	if (NextWaveSecondsPassed <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Wave number Spawned: %d"), WaveNumber);
		HandleSpawnWave();
		return;
	}

	OnWaveCountdownChanged.Broadcast();
	
}

bool ATWDGameModeBase::AreSpawnersActive()
{
	for (ASpawnBase* Spawner : CachedSpawnwers)
	{
		if (Spawner->GetIsSpawnerActive())
		{
			return true;
		}
	}
	return false;
}

void ATWDGameModeBase::TryFinishWave()
{
	if (WaveState != EWaveState::WaveActive || !EnemiesInTheWorld.IsEmpty() || AreSpawnersActive()) return;

	WaveState = EWaveState::Preparation;

	if (ATWDPlayerController* PlayerController = Cast<ATWDPlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		PlayerController->RespawnAfterWave();
	}

	NextWaveSecondsPassed = SecondsBetweenWaves;
	WaveNumber++;
	OnWaveCountdownChanged.Broadcast();
	UE_LOG(LogTemp, Warning, TEXT("Wave ended prepare for next wave"));
	GetWorld()->GetTimerManager().SetTimer(UpdateUITimerHandle, this, &ATWDGameModeBase::UpdateUITimerFinished, 1.f, true);

}
