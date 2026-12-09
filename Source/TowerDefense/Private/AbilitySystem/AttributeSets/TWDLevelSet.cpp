// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AttributeSets/TWDLevelSet.h"
#include "GameplayEffectExtension.h"
#include "Player/TWDPlayerState.h"

void UTWDLevelSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	if (Data.EvaluatedData.Attribute == GetIncomingXpAttribute())
	{
		const float XpIncoming = GetIncomingXp();

		SetIncomingXp(0.f);
		
		float RequiredXp = GetMaxXp();

		const float MaxXpIncreasePerLevel = 20.f;
		float RemainingXp = GetXp() + XpIncoming;

		const int32 OldLevel = FMath::RoundToInt(GetCurrentLevel());
		int32 NewLevel = OldLevel;


		while (RemainingXp >= RequiredXp)
		{
			RemainingXp -= RequiredXp;
			NewLevel++;
			RequiredXp += MaxXpIncreasePerLevel;
		}

		if (NewLevel > OldLevel)
		{
			SetMaxXp(RequiredXp);
		}

		SetXp(RemainingXp);

		if (NewLevel > OldLevel)
		{
			SetCurrentLevel(NewLevel);

			if (ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningActor()))
			{
				PlayerState->GrantLevelReward(OldLevel, NewLevel);
			}
		}
	}

	if (Data.EvaluatedData.Attribute == GetXpAttribute())
	{
		SetXp(FMath::Clamp(GetXp(), 0.f, GetMaxXp()));
	}
}
