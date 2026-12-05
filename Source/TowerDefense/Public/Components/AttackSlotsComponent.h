// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AttackSlotsComponent.generated.h"

class UEnvQuery;
class ATWDEnemyCharacter;
struct FEnvQueryResult;

USTRUCT(BlueprintType)
struct FSlotInfo
{
	GENERATED_BODY()

public:

	FVector SlotLocations;

	int32 SlotID = 0;

	bool bIsRangeSlot = false;

	UPROPERTY()
	TWeakObjectPtr<APawn> ReservedBy;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TOWERDEFENSE_API UAttackSlotsComponent : public UActorComponent
{
	GENERATED_BODY()

public:	

	UAttackSlotsComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere)
	float SlotWorldZ = 10.f;
protected:

	virtual void BeginPlay() override;

private:	

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UEnvQuery> SlotsQuery;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UEnvQuery> RangeSlotsQuery;

	TArray<FSlotInfo> SlotAvailabilityList;

	void OnMeleeSlotsGenerated(TSharedPtr<FEnvQueryResult> Result);
	void OnRangeSlotsGenerated(TSharedPtr<FEnvQueryResult> Result);
	void AddGeneratedSlots(TSharedPtr<FEnvQueryResult> Result, bool bIsSlotRange);


public:

	bool HasSlotAlreadyReserved(const APawn* PawnToCheck);
	bool AreSlotsAvailable(bool bWantsRangeSlot);
	bool TryReserveSlotForPawn(APawn* PawnToReserve, bool bWantsRangeSlot,FVector& OutLocation);
	void ReleaseSlotForPawn(APawn* PawnToRelease);
		
};
