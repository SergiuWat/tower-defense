// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/TWDEnemyCharacter.h"
#include "TWDEnemyHealer.generated.h"

class USphereComponent;
/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API ATWDEnemyHealer : public ATWDEnemyCharacter
{
	GENERATED_BODY()

public:
	ATWDEnemyHealer();

	ATWDEnemyCharacter* FindBestHealTarget();
	bool CanHealTarget(const ATWDEnemyCharacter* Target) const;
	bool IsLocationInHealRange(const FVector& Location) const;

private:

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> HealRange;
};
