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
		
		const float XpPerLevel = GetMaxXp();
		const float TotalXp = GetXp() + XpIncoming;
		const int32 LevelsGained = FMath::FloorToInt(TotalXp / XpPerLevel);

		SetXp(TotalXp - LevelsGained * XpPerLevel);

		if (LevelsGained > 0)
		{
			const int32 OldLevel = FMath::RoundToInt(GetCurrentLevel());
			const int32 NewLevel = OldLevel + LevelsGained;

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
