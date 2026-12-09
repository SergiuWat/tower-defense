// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/Enemies/LichShootProjectile.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "TWDGameplayTags.h"
#include "Components/SkeletalMeshComponent.h"
#include "Weapons/Projectiles/ProjectileBase.h"
#include "AIController.h"
#include "Character/TWDEnemyHealer.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Engine/World.h"
#include "Player/TWDAIController.h"

ULichShootProjectile::ULichShootProjectile()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void ULichShootProjectile::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo * ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData * TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ATWDEnemyHealer* Lich = Cast<ATWDEnemyHealer>(GetAvatarActorFromActorInfo());

	if (!IsValid(Lich) || !IsValid(AttackMontage) || !ProjectileClass || !IsValid(Lich->GetMesh()) || !Lich->GetMesh()->DoesSocketExist(LaunchSocket))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UAbilityTask_WaitGameplayEvent* WaitShootEvent = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, TWDGameplayTags::Event::Weapon::TWDGameplayTags_Event_Weapon_LaunchProjectile, nullptr, false, true);
	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, AttackMontage, 1.f, NAME_None, true, 1.f, 0.f, true);

	if (!IsValid(WaitShootEvent) || !IsValid(MontageTask))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	WaitShootEvent->EventReceived.AddDynamic(this, &ULichShootProjectile::OnLaunchEvent);
	MontageTask->OnCompleted.AddDynamic(this, &ULichShootProjectile::OnPlayAndWaitTaskEventTriggerCompleted);
	MontageTask->OnInterrupted.AddDynamic(this, &ULichShootProjectile::OnPlayAndWaitTaskEventTriggerInterrupted);
	MontageTask->OnCancelled.AddDynamic(this, &ULichShootProjectile::OnPlayAndWaitTaskEventTriggerInterrupted);

	WaitShootEvent->ReadyForActivation();
	MontageTask->ReadyForActivation();
}

void ULichShootProjectile::OnLaunchEvent(FGameplayEventData Payload)
{
	ATWDEnemyHealer* Lich = Cast<ATWDEnemyHealer>(GetAvatarActorFromActorInfo());

	if (!IsValid(Lich) || !IsValid(Payload.Target)) return;

	const FVector LaunchSocketLocation = Lich->GetMesh()->GetSocketLocation(LaunchSocket);
	const FVector AimLocation = Payload.Target->GetActorLocation();
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = Lich;
	SpawnParams.Instigator = Lich;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AProjectileBase* Projectile = Lich->GetWorld()->SpawnActor<AProjectileBase>(ProjectileClass, LaunchSocketLocation, FRotator(), SpawnParams);

	if (!IsValid(Projectile)) return;

	if (const ATWDAIController* AIController = Cast<ATWDAIController>(Lich->GetController()))
	{
		Projectile->Damage = AIController->ProfileTest.LichHealProjectileDamage;
	}

	Projectile->LaunchToward(AimLocation);
}

void ULichShootProjectile::OnPlayAndWaitTaskEventTriggerCompleted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void ULichShootProjectile::OnPlayAndWaitTaskEventTriggerInterrupted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}
