// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/Enemies/ShootProjectile.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Animation/AnimMontage.h"
#include "Components/BaseCombatComponent.h"
#include "Weapons/WeaponBase.h"
#include "Animation/AnimInstance.h"
#include "Weapons/Projectiles/ProjectileBase.h"
#include "Weapons/RangeWeaponBase.h"
#include "TWDGameplayTags.h"
#include "Player/TWDAIController.h"

UShootProjectile::UShootProjectile()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UShootProjectile::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo * ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData * TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	UAbilityTask_WaitGameplayEvent* WaitShootEvent = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, TWDGameplayTags::Event::Weapon::TWDGameplayTags_Event_Weapon_LaunchProjectile, nullptr, false, true);

	if (!IsValid(WaitShootEvent))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	WaitShootEvent->EventReceived.AddDynamic(this, &UShootProjectile::ShootProjectile);
	WaitShootEvent->ReadyForActivation();

	if (!IsValid(AttackMontage) || !IsValid(BowMontage))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, AttackMontage, 1.5f, NAME_None, true, 1.f, 0.f, true);
	
	if (!IsValid(MontageTask))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	MontageTask->OnBlendedIn.AddDynamic(this, &UShootProjectile::OnPlayAndWaitTaskEventBlendIn);
	MontageTask->OnCompleted.AddDynamic(this, &UShootProjectile::OnPlayAndWaitTaskEventTriggerCompleted);
	MontageTask->OnInterrupted.AddDynamic(this, &UShootProjectile::OnPlayAndWaitTaskEventTriggerInterrupted);
	MontageTask->OnCancelled.AddDynamic(this, &UShootProjectile::OnPlayAndWaitTaskEventTriggerInterrupted);

	MontageTask->ReadyForActivation();
	ActivateAnimationOnBow();
}

void UShootProjectile::ShootProjectile(FGameplayEventData Payload)
{
	if (!IsValid(LoadedArrow))
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
		return;
	}

	if (!IsValid(Payload.Target))
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
		return;
	}

	const FVector AimLocation = Payload.Target->GetActorLocation();
	LoadedArrow->LaunchToward(AimLocation);
	
}

void UShootProjectile::ActivateAnimationOnBow()
{
	UBaseCombatComponent* CombatComponent = GetAvatarActorFromActorInfo()->FindComponentByClass<UBaseCombatComponent>();

	if (!IsValid(CombatComponent)) return;

	AWeaponBase* Bow = CombatComponent->GetCharacterPrimayWeaponEquipped();

	if (!IsValid(Bow) || !IsValid(Bow->GetWeaponMesh())) return;

	if (UAnimInstance* BowAnimInstance = Bow->GetWeaponMesh()->GetAnimInstance())
	{
		BowAnimInstance->Montage_Play(BowMontage, 1.5f);
	}

}

void UShootProjectile::OnPlayAndWaitTaskEventBlendIn()
{
	UBaseCombatComponent* CombatComponent = GetAvatarActorFromActorInfo()->FindComponentByClass<UBaseCombatComponent>();

	if (!IsValid(CombatComponent)) return;

	ARangeWeaponBase* Bow = Cast<ARangeWeaponBase>(CombatComponent->GetCharacterPrimayWeaponEquipped());

	if (!IsValid(Bow) || !IsValid(Bow->GetWeaponMesh())) return;

	FTransform SpawnTransform = Bow->GetWeaponMesh()->GetSocketTransform(Bow->ArrowSocket);
	SpawnTransform.SetRotation(FQuat(FRotator(0.f, 0.f, 90.f)));

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParameters.Owner = GetAvatarActorFromActorInfo();
	SpawnParameters.Instigator = Cast<APawn>(GetAvatarActorFromActorInfo());

	LoadedArrow = GetWorld()->SpawnActor<AProjectileBase>(ArrowToSpawnClass, SpawnTransform, SpawnParameters);

	if (!IsValid(LoadedArrow))
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
		return;
	}

	if (const ATWDAIController* AIController = Cast<ATWDAIController>(LoadedArrow->GetInstigatorController()))
	{
		LoadedArrow->Damage = AIController->ProfileTest.SkeliRangeProjectileDamage;
	}

	FAttachmentTransformRules AttachmentRules(
		EAttachmentRule::SnapToTarget,
		EAttachmentRule::SnapToTarget,
		EAttachmentRule::KeepWorld,
		false
	);

	bool bWasSuccesfull = LoadedArrow->AttachToComponent(Bow->GetWeaponMesh(), AttachmentRules, Bow->ArrowSocket);

	if (!bWasSuccesfull)
	{
		LoadedArrow->Destroy();
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
		return;
	}
}

void UShootProjectile::OnPlayAndWaitTaskEventTriggerCompleted()
{

	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UShootProjectile::OnPlayAndWaitTaskEventTriggerInterrupted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}
