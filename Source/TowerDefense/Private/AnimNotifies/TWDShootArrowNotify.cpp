// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/TWDShootArrowNotify.h"
#include "Weapons/Projectiles/ProjectileBase.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "TWDGameplayTags.h"

void UTWDShootArrowNotify::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	APawn* Instigator = Cast<APawn>(MeshComp->GetOwner());
	if (!IsValid(Instigator)) return;

	AAIController* Controller = Cast<AAIController>(Instigator->GetController());
	if (!IsValid(Controller)) return;

	UBlackboardComponent* Blackboard = Controller->GetBlackboardComponent();
	if (!IsValid(Blackboard)) return;

	AActor* Target = Cast<AActor>(Blackboard->GetValueAsObject(TEXT("TargetActor")));
	if (!IsValid(Target)) return;
	
	FGameplayEventData Payload;
	Payload.Target = Target;
	Payload.Instigator = MeshComp->GetOwner();

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(MeshComp->GetOwner(), TWDGameplayTags::Event::Weapon::TWDGameplayTags_Event_Weapon_LaunchProjectile, Payload);

}
