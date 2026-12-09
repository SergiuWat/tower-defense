// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/Player/Block.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Animation/AnimMontage.h"
#include "AbilitySystem/AttributeSets/TWDStaminaSet.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "GameplayEffect.h"
#include "Character/TWDPlayerCharacter.h"

UBlock::UBlock()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UBlock::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();

	if (!IsValid(SourceASC))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (!IsValid(BlockMontage))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	const UTWDStaminaSet* Stats = SourceASC->GetSet<UTWDStaminaSet>();

	FGameplayEffectSpecHandle DrainSpec = SourceASC->MakeOutgoingSpec(StaminaDrainEffectClass, GetAbilityLevel(), SourceASC->MakeEffectContext());

	StaminaDrainHandle = SourceASC->ApplyGameplayEffectSpecToSelf(*DrainSpec.Data.Get());
	if (!StaminaDrainHandle.IsValid())
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	StaminaChangedHandle = SourceASC->GetGameplayAttributeValueChangeDelegate(UTWDStaminaSet::GetStaminaAttribute()).AddUObject(this, &UBlock::HandleStaminaChanged);


	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, BlockMontage, 1.f, NAME_None, true, 1.f, 0.f, true);

	if (!IsValid(MontageTask))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	ATWDPlayerCharacter* PlayerCharacter = GetPlayerCharacterFromActorInfo();

	if (IsValid(BlockAuraVFX) && IsValid(PlayerCharacter))
	{
		ActiveShieldAura = UNiagaraFunctionLibrary::SpawnSystemAttached(BlockAuraVFX, PlayerCharacter->GetRootComponent(), NAME_None, FVector::ZeroVector, FRotator::ZeroRotator, EAttachLocation::KeepRelativeOffset, false);
	}

	MontageTask->OnCompleted.AddDynamic(this, &UBlock::OnPlayAndWaitTaskEventTriggerCompleted);
	MontageTask->OnInterrupted.AddDynamic(this, &UBlock::OnPlayAndWaitTaskEventTriggerInterrupted);

	MontageTask->ReadyForActivation();
}

void UBlock::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	UAbilitySystemComponent* ASC = ActorInfo ? ActorInfo->AbilitySystemComponent.Get() : nullptr;

	if (IsValid(ASC))
	{
		if (StaminaChangedHandle.IsValid())
		{
			ASC->GetGameplayAttributeValueChangeDelegate(UTWDStaminaSet::GetStaminaAttribute()).Remove(StaminaChangedHandle);
		}

		if (StaminaDrainHandle.IsValid())
		{
			ASC->RemoveActiveGameplayEffect(StaminaDrainHandle);
		}
	}

	StaminaChangedHandle.Reset();
	StaminaDrainHandle = FActiveGameplayEffectHandle();

	if (IsValid(ActiveShieldAura))
	{
		ActiveShieldAura->DestroyComponent();
	}

	ActiveShieldAura = nullptr;

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UBlock::HandleStaminaChanged(const FOnAttributeChangeData& Data)
{
	if (Data.NewValue <= 0.f && IsActive())
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
	}
}

void UBlock::OnPlayAndWaitTaskEventTriggerCompleted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
	return;
}

void UBlock::OnPlayAndWaitTaskEventTriggerInterrupted()
{

	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
	return;
}
