// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/Death.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "AbilitySystemComponent.h"
#include "TWDGameplayTags.h"
#include "Character/TWDEnemyCharacter.h"
#include "AbilitySystemGlobals.h"
#include "Components/BaseCombatComponent.h"
#include "Weapons/WeaponBase.h"
#include "Character/TWDPlayerCharacter.h"
#include "Towers/TowerBase.h"
#include "Kismet/GameplayStatics.h"
#include "Player/TWDPlayerController.h"
#include "Player/TWDPlayerState.h"
#include "GameMods/TWDGameModeBase.h"
#include "Components/CapsuleComponent.h"

void UDeath::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	//
	// Send gameplay effect
	//

	if (TriggerEventData)
	{
		TryGrantingXP();
		TryGrantingGold();
	}

	if (ATWDEnemyCharacter* Enemy = Cast<ATWDEnemyCharacter>(GetAvatarActorFromActorInfo()))
	{
		if (ATWDGameModeBase* GameMode = GetWorld()->GetAuthGameMode<ATWDGameModeBase>())
		{
			GameMode->HandleEnemyRemoved(Enemy);
			Enemy->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		}
	}

	checkf(IsValid(DeathMontage), TEXT("Please provide a valid HitReactMontage"));
	
	GetAvatarActorFromActorInfo()->SetLifeSpan(DeathDuration);

	UBaseCombatComponent* CombatComponent = GetAvatarActorFromActorInfo()->FindComponentByClass<UBaseCombatComponent>();
	if (CombatComponent)
	{
		AWeaponBase* PrimaryWeapon = CombatComponent->GetCharacterPrimayWeaponEquipped();

		if (IsValid(PrimaryWeapon))
		{
			PrimaryWeapon->SetLifeSpan(DeathDuration);
		}

		AWeaponBase* SecundaryWeapon = CombatComponent->GetCharacterSecundaryWeaponEquipped();

		if (IsValid(SecundaryWeapon))
		{
			SecundaryWeapon->SetLifeSpan(DeathDuration);
		}
	}

	if (!IsValid(DeathMontage))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, true);
		return;
	}

	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, DeathMontage, 1.f, NAME_None, true, 1.f, 0.f, false);
	
	if (!IsValid(MontageTask))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, true);
		return;
	}

	MontageTask->ReadyForActivation();

}

void UDeath::TryGrantingXP()
{
	if (ATWDEnemyCharacter* Enemy = Cast<ATWDEnemyCharacter>(GetAvatarActorFromActorInfo()))
	{
		if (!IsValid(CurrentEventData.Instigator)) return;

		UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(CurrentEventData.Instigator);

		if (!IsValid(TargetASC)) return;

		const FGameplayTag& XpTag = TWDGameplayTags::Enemies::Data::TWDGameplayTags_Enemies_Data_Xp;

		TrySendGameplayEffectToActor(TargetASC, FGameplayEffectContextHandle(), XPRewardEffectClass, XpTag, Enemy->XPReward);
		
	}
}

void UDeath::TryGrantingGold()
{
	if (ATWDEnemyCharacter* Enemy = Cast<ATWDEnemyCharacter>(GetAvatarActorFromActorInfo()))
	{
		if (!IsValid(CurrentEventData.Instigator)) return;

		if (CurrentEventData.Instigator->IsA(ATWDPlayerCharacter::StaticClass()) || CurrentEventData.Instigator->IsA(ATowerBase::StaticClass()))
		{
			ATWDPlayerController* PlayerController = Cast<ATWDPlayerController>(UGameplayStatics::GetPlayerController(this, 0));
			
			if (!IsValid(PlayerController)) return;

			ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(PlayerController->PlayerState);

			if (!IsValid(PlayerState)) return;

			PlayerState->AddGold(Enemy->GoldReward);
		}
	}
}
