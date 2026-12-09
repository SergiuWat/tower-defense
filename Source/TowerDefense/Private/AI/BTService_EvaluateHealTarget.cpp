// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BTService_EvaluateHealTarget.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Character/TWDEnemyHealer.h"
#include "AbilitySystemComponent.h"
#include "GameplayTagContainer.h"
#include "TWDGameplayTags.h"

UBTService_EvaluateHealTarget::UBTService_EvaluateHealTarget()
{
	NodeName = "Evaluate Heal Target";
    INIT_SERVICE_NODE_NOTIFY_FLAGS();
    bNotifyTick = true;
    bCallTickOnSearchStart = true;
    Interval = 0.3f;
}

void UBTService_EvaluateHealTarget::TickNode(UBehaviorTreeComponent & OwnerComp, uint8 * NodeMemory, float DeltaSeconds)
{
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

    UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
    AAIController* Controller = OwnerComp.GetAIOwner();

    if (!IsValid(Blackboard) || !IsValid(Controller)) return;

    ATWDEnemyHealer* Healer = Cast<ATWDEnemyHealer>(Controller->GetPawn());

    // added static here so we wont initialize this again every tick
    static const FGameplayTag HealCooldownTag = TWDGameplayTags::Cooldowns::TWDGameplayTags_Cooldowns_Enemies_Heal;

    const UAbilitySystemComponent* ASC = IsValid(Healer) ? Healer->GetAbilitySystemComponent() : nullptr;

    ATWDEnemyCharacter* NewTarget = nullptr;

    if (IsValid(ASC) && !ASC->HasMatchingGameplayTag(HealCooldownTag))
    {
        NewTarget = Healer->FindBestHealTarget();
    }

    const FName HealTargetKey(TEXT("HealTarget"));

    if (Blackboard->GetValueAsObject(HealTargetKey) == NewTarget) return;

    Blackboard->SetValueAsObject(HealTargetKey, NewTarget);
}
