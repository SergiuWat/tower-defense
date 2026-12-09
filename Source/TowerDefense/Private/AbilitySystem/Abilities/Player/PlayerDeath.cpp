// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/Player/PlayerDeath.h"
#include "TWDGameplayTags.h"
#include "Character/TWDPlayerCharacter.h"
#include "Player/TWDPlayerController.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

UPlayerDeath::UPlayerDeath()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

    FAbilityTriggerData DeathTrigger;

    DeathTrigger.TriggerTag = TWDGameplayTags::Event::TWDGameplayTags_Event_Death;
    DeathTrigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;

    AbilityTriggers.Add(DeathTrigger);
}

void UPlayerDeath::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo * ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData * TriggerEventData)
{

    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    ATWDPlayerCharacter* PlayerCharacter = Cast<ATWDPlayerCharacter>(GetAvatarActorFromActorInfo());
    ATWDPlayerController* PlayerController = IsValid(PlayerCharacter) ? Cast<ATWDPlayerController>(PlayerCharacter->GetController()) : nullptr;

    if (!IsValid(PlayerController) || PlayerController->IsPlayerDead())
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    DeathController = PlayerController;
    PlayerController->BeginPlayerDeath();

    if (!IsValid(DeathMontage))
    {
       
        OnDeathMontageFinished();
        return;
    }

    UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, DeathMontage);

    if (!IsValid(MontageTask))
    {
        OnDeathMontageFinished();
        return;
    }

    
    MontageTask->OnCompleted.AddDynamic(this, &UPlayerDeath::OnDeathMontageFinished);
    MontageTask->OnInterrupted.AddDynamic(this, &UPlayerDeath::OnDeathMontageFinished);
    MontageTask->OnCancelled.AddDynamic(this, &UPlayerDeath::OnDeathMontageFinished);
    MontageTask->ReadyForActivation();

}

void UPlayerDeath::OnDeathMontageFinished()
{
    if (!DeathController.IsValid()) return;

    const TWeakObjectPtr<ATWDPlayerController> PlayerController = DeathController;
    DeathController.Reset();

    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);

    if (PlayerController.IsValid())
    {
        PlayerController->EnterDeathSpectator();
        
    }
}
