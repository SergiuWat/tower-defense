// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/Enemies/HealAlly.h"
#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Character/TWDEnemyHealer.h"
#include "GameplayEffect.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "NiagaraFunctionLibrary.h"

void UHealAlly::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ATWDEnemyHealer* Healer = Cast<ATWDEnemyHealer>(GetAvatarActorFromActorInfo());
	AAIController* Controller = IsValid(Healer) ? Cast<AAIController>(Healer->GetController()) : nullptr;
	UBlackboardComponent* Blackboard = IsValid(Controller) ? Controller->GetBlackboardComponent() : nullptr;
	ATWDEnemyCharacter* Ally = IsValid(Blackboard) ? Cast<ATWDEnemyCharacter>(Blackboard->GetValueAsObject(TEXT("HealTarget"))) : nullptr;

	if (!IsValid(Healer) || !Healer->CanHealTarget(Ally) || !HealEffectClass)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();
	UAbilitySystemComponent* TargetASC = Ally->GetAbilitySystemComponent();
	FGameplayEffectSpecHandle HealSpec = MakeOutgoingGameplayEffectSpec(HealEffectClass, GetAbilityLevel());

	if (!IsValid(SourceASC) || !IsValid(TargetASC) || !HealSpec.IsValid() || !CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	SourceASC->ApplyGameplayEffectSpecToTarget(*HealSpec.Data.Get(), TargetASC);

	if (IsValid(HealVFX))
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(Ally, HealVFX, Ally->GetActorLocation());
	}

	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, HealMontage, 1.5f, NAME_None, true, 1.f, 0.f, true);

	if (!IsValid(MontageTask))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	MontageTask->OnCompleted.AddDynamic(this, &UHealAlly::OnPlayAndWaitTaskEventTriggerCompleted);
	MontageTask->OnInterrupted.AddDynamic(this, &UHealAlly::OnPlayAndWaitTaskEventTriggerInterrupted);
	MontageTask->OnCancelled.AddDynamic(this, &UHealAlly::OnPlayAndWaitTaskEventTriggerInterrupted);

	MontageTask->ReadyForActivation();	
	//EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void UHealAlly::OnPlayAndWaitTaskEventTriggerCompleted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UHealAlly::OnPlayAndWaitTaskEventTriggerInterrupted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}
