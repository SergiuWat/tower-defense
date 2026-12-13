// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/TWDPlayerState.h"
#include "AbilitySystem/TWDAbilitySystemComponent.h"
#include "AbilitySystem/AttributeSets/TWDHealthSet.h"
#include "AbilitySystem/AttributeSets/TWDManaSet.h"
#include "AbilitySystem/AttributeSets/TWDLevelSet.h"
#include "AbilitySystem/AttributeSets/TWDPlayerStatsSet.h"
#include "AbilitySystem/AttributeSets/TWDStaminaSet.h"
#include "AbilitySystem/Abilities/Player/PlayerCharacterGameplayAbility.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"

ATWDPlayerState::ATWDPlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UTWDAbilitySystemComponent>("AbilitySystemComponent");

	HealthSet = CreateDefaultSubobject<UTWDHealthSet>("HealthSet");
	ManaSet = CreateDefaultSubobject<UTWDManaSet>("ManaSet");
	LevelSet = CreateDefaultSubobject<UTWDLevelSet>("LevelSet");
	PlayerStatsSet = CreateDefaultSubobject<UTWDPlayerStatsSet>("PlayerStatsSet");
	StaminaSet = CreateDefaultSubobject<UTWDStaminaSet>("StaminaSet");
}

UAbilitySystemComponent* ATWDPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ATWDPlayerState::AddGold(int32 Amount)
{
	if (Amount <= 0) return;

	Gold += Amount;
	OnGoldChanged.Broadcast(Gold);
}

bool ATWDPlayerState::TrySpendGold(int32 Cost)
{
	if (Cost <= 0 || Gold < Cost) return false;
	
	Gold -= Cost;
	OnGoldChanged.Broadcast(Gold);
	return true;
}

void ATWDPlayerState::RestorePlayerFullHp()
{
	if (IsValid(HealthSet))
	{
		HealthSet->SetHealth(HealthSet->GetMaxHealth());
	}
}

void ATWDPlayerState::RestoreResourcesAfterDeath()
{
	if (IsValid(HealthSet)) HealthSet->SetHealth(HealthSet->GetMaxHealth());
	if (IsValid(ManaSet)) ManaSet->SetMana(ManaSet->GetMaxMana());
	if (IsValid(StaminaSet)) StaminaSet->SetStamina(StaminaSet->GetMaxStamina());
}

void ATWDPlayerState::GrantLevelReward(int32 OldLevel, int32 NewLevel)
{
	if (!IsValid(PlayerStatsSet) || NewLevel <= OldLevel) return;

	const int32 StatsPointGained = (NewLevel - OldLevel) * SkillPointsPerLevel;

	const int32 SkillPointsGained = (NewLevel / 5) - (OldLevel / 5);

	PlayerStatsSet->SetStatsPointsToSpend(PlayerStatsSet->GetStatsPointsToSpend() + StatsPointGained);
	
	AActor* PlayerAvatar = AbilitySystemComponent->GetAvatarActor();
	if (IsValid(PlayerAvatar) && IsValid(LevelUpVFX) && IsValid(LevelUpSoundEffect))
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(PlayerAvatar, LevelUpVFX, PlayerAvatar->GetActorLocation());
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), LevelUpSoundEffect, PlayerAvatar->GetActorLocation());
	}

	if (SkillPointsGained > 0)
	{
		PlayerStatsSet->SetSkillPointsToSpend(PlayerStatsSet->GetSkillPointsToSpend() + SkillPointsGained);
	}
}

void ATWDPlayerState::AddStrengthPoints(int32 PointsToAdd)
{
	if (!IsValid(PlayerStatsSet)) return;
	if (!(PlayerStatsSet->GetStatsPointsToSpend() >= PointsToAdd)) return;


	PlayerStatsSet->SetStrength(PlayerStatsSet->GetStrength() + PointsToAdd);
	StaminaSet->SetMaxStamina(StaminaSet->GetMaxStamina() + PointsToAdd * MaxStaminaPerStrength);
	PlayerStatsSet->SetStatsPointsToSpend(PlayerStatsSet->GetStatsPointsToSpend() - PointsToAdd);
}

void ATWDPlayerState::AddVitalityPoints(int32 PointsToAdd)
{
	if (!IsValid(PlayerStatsSet)) return;
	if (!(PlayerStatsSet->GetStatsPointsToSpend() >= PointsToAdd)) return;


	PlayerStatsSet->SetVitality(PlayerStatsSet->GetVitality() + PointsToAdd);
	HealthSet->SetMaxHealth(HealthSet->GetMaxHealth() + PointsToAdd * MaxHealthPerVitality);
	PlayerStatsSet->SetStatsPointsToSpend(PlayerStatsSet->GetStatsPointsToSpend() - PointsToAdd);
}

void ATWDPlayerState::AddIntelligencePoints(int32 PointsToAdd)
{
	if (!IsValid(PlayerStatsSet)) return;
	if (!(PlayerStatsSet->GetStatsPointsToSpend() >= PointsToAdd)) return;

	PlayerStatsSet->SetIntelligence(PlayerStatsSet->GetIntelligence() + PointsToAdd);
	ManaSet->SetMaxMana(ManaSet->GetMaxMana() + PointsToAdd * MaxManaPerIntelligence);
	PlayerStatsSet->SetStatsPointsToSpend(PlayerStatsSet->GetStatsPointsToSpend() - PointsToAdd);
}

bool ATWDPlayerState::AreTherePointsAvailableToSpend()
{
	if (!IsValid(PlayerStatsSet)) return false;

	return PlayerStatsSet->GetStatsPointsToSpend() > 0;
}

bool ATWDPlayerState::CanUnlockSkill(TSubclassOf<UGameplayAbility> AbilityClass) const
{
	if (!AbilityClass || !IsValid(AbilitySystemComponent) || !IsValid(PlayerStatsSet)) return false;
	if (PlayerStatsSet->GetSkillPointsToSpend() < 1.f) return false;

	const UPlayerCharacterGameplayAbility* AbilityDefaults = Cast<UPlayerCharacterGameplayAbility>(AbilityClass.GetDefaultObject());
	if (AbilityDefaults && AbilityDefaults->bUsesAbilitySlot && SpellSlots.Num() >= MaxSpellSlots) return false;

	return AbilitySystemComponent->FindAbilitySpecFromClass(AbilityClass) == nullptr;
}

bool ATWDPlayerState::TryUnlockSkill(TSubclassOf<UGameplayAbility> AbilityClass)
{
	if (!CanUnlockSkill(AbilityClass)) return false;

	FGameplayAbilitySpec AbilitySpec(AbilityClass);
	AbilitySpec.Level = 1;
	AbilitySpec.SourceObject = AbilitySystemComponent->GetAvatarActor();

	const FGameplayAbilitySpecHandle Handle = AbilitySystemComponent->GiveAbilityIfMissing(AbilitySpec);
	if (!Handle.IsValid()) return false;

	const UPlayerCharacterGameplayAbility* AbilityDefaults = Cast<UPlayerCharacterGameplayAbility>(AbilityClass.GetDefaultObject());
	if (AbilityDefaults && AbilityDefaults->bUsesAbilitySlot)
	{
		SpellSlots.Add(Handle);
	}

	PlayerStatsSet->SetSkillPointsToSpend(PlayerStatsSet->GetSkillPointsToSpend() - 1.f);
	return true;
}

FGameplayAbilitySpecHandle ATWDPlayerState::GetSpellSlotHandle(int32 SlotIndex) const
{
	if (!SpellSlots.IsValidIndex(SlotIndex)) return FGameplayAbilitySpecHandle();
	return SpellSlots[SlotIndex];
}
