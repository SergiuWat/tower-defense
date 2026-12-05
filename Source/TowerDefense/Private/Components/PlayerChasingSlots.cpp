// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/PlayerChasingSlots.h"
#include "Data/AIProfileDataBase.h"
#include "GameFramework/Pawn.h"


bool UPlayerChasingSlots::TryRegisterAttacker(APawn* Attacker)
{
	if (!IsValid(Attacker) || !IsValid(EncounterProfile)) return false;

    const TWeakObjectPtr<APawn> AttackerKey(Attacker);

    if (Attackers.Contains(AttackerKey)) return true;

    for (const TWeakObjectPtr<APawn>& ExistingAttacker : Attackers.Array())
    {
        if (!ExistingAttacker.IsValid()) Attackers.Remove(ExistingAttacker);
    }

    const int32 Limit = FMath::Max(0, EncounterProfile->AIProfileTest.MaxPlayerAttackers);

    if (Attackers.Num() >= Limit) return false;

    Attackers.Add(AttackerKey);
    return true;
}

void UPlayerChasingSlots::ReleaseAttacker(APawn* Attacker)
{

    if (Attacker)
    {
        Attackers.Remove(Attacker);
    }
}
