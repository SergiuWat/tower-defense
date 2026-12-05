// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerChasingSlots.generated.h"

class APawn;
class UAIProfileDataBase;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TOWERDEFENSE_API UPlayerChasingSlots : public UActorComponent
{
	GENERATED_BODY()

public:	

	bool TryRegisterAttacker(APawn* Attacker);
	void ReleaseAttacker(APawn* Attacker);

private:
	UPROPERTY(EditDefaultsOnly, Category = "AI")
	TObjectPtr<UAIProfileDataBase> EncounterProfile;

	TSet<TWeakObjectPtr<APawn>> Attackers;
};
