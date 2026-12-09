// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TWDAITypes.generated.h"

USTRUCT(BlueprintType)
struct FAIProfileTest
{
	GENERATED_BODY()

public:

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	bool bConsiderThreatLevel = true;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	bool bUseEQSForStructures = false;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	bool bDisableRetreatForHeal = false;

	UPROPERTY(EditDefaultsOnly, Category = "AI", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float RetreatHealthRatio = 0.35f;

	UPROPERTY(EditDefaultsOnly, Category = "AI", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float ResumeCombatHealthRatio = 0.75f;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	float AggroMemorySeconds = 3.f;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	int32 MaxPlayerAttackers = 10;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	int32 SkeliMeleeWeaponDamage = 15;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	int32 SkeliRangeProjectileDamage = 10;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	int32 LichHealProjectileDamage = 5;
};