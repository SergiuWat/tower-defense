// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/Player/PlayerProjectileSpell.h"
#include "Character/TWDPlayerCharacter.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/AttributeSets/TWDPlayerStatsSet.h"
#include "Weapons/Projectiles/ProjectileBase.h"

void UPlayerProjectileSpell::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ATWDPlayerCharacter* PlayerCharacter = GetPlayerCharacterFromActorInfo();
	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();

	if (!IsValid(SourceASC) || !IsValid(PlayerCharacter))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	const UTWDPlayerStatsSet* Stats = SourceASC->GetSet<UTWDPlayerStatsSet>();

	const FRotator AimRotaion(0.f, PlayerCharacter->GetControlRotation().Yaw, 0.f);
	const FVector Direction = AimRotaion.Vector();

	const FVector SpawnLocation = PlayerCharacter->GetActorLocation() + Direction * 40;

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = PlayerCharacter;
	SpawnParams.Instigator = PlayerCharacter;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AProjectileBase* Projectile = PlayerCharacter->GetWorld()->SpawnActor<AProjectileBase>(ProjectileClass, SpawnLocation, AimRotaion, SpawnParams);

	if (!IsValid(Projectile))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	Projectile->Damage += Stats->GetIntelligence() * DamagePerIntelligence;
	Projectile->LaunchToward(SpawnLocation + Direction * 1000.f);
	PlayCastSoundAtLocation(SpawnLocation);

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
