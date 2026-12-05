// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/TWDEnemyHealer.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/AttributeSets/TWDHealthSet.h"
#include "Components/SphereComponent.h"
#include "TWDGameplayTags.h"

ATWDEnemyHealer::ATWDEnemyHealer()
{
	HealRange = CreateDefaultSubobject<USphereComponent>("HealRange");
	HealRange->SetupAttachment(GetRootComponent());

	HealRange->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	HealRange->SetCollisionResponseToAllChannels(ECR_Ignore);
	HealRange->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	HealRange->SetGenerateOverlapEvents(true);
	HealRange->SetCanEverAffectNavigation(false);
}

ATWDEnemyCharacter* ATWDEnemyHealer::FindBestHealTarget()
{
	TArray<AActor*> NearbyActors;
	HealRange->GetOverlappingActors(NearbyActors, ATWDEnemyCharacter::StaticClass());

	ATWDEnemyCharacter* BestTarget = nullptr;
	float LowestHealthRatio = 1.f;

	for (AActor* Actor : NearbyActors)
	{
		ATWDEnemyCharacter* Ally = Cast<ATWDEnemyCharacter>(Actor);
		if (!CanHealTarget(Ally)) continue;

		const UTWDHealthSet* HPSet = Ally->GetAbilitySystemComponent()->GetSet<UTWDHealthSet>();
		const float HealthRation = HPSet->GetHealth() / HPSet->GetMaxHealth();

		if (HealthRation < LowestHealthRatio)
		{
			LowestHealthRatio = HealthRation;
			BestTarget = Ally;
		}
	}

	return BestTarget;
}

bool ATWDEnemyHealer::CanHealTarget(const ATWDEnemyCharacter* Target) const
{
	if (!IsValid(Target) || Target == this || !HealRange->IsOverlappingActor(Target)) return false;

	const UAbilitySystemComponent* ASC = Target->GetAbilitySystemComponent();
	if (!IsValid(ASC) || ASC->HasMatchingGameplayTag(TWDGameplayTags::State::TWDGameplayTags_State_Death)) return false;

	const UTWDHealthSet* HPSet = ASC->GetSet<UTWDHealthSet>();
	return HPSet && HPSet->GetHealth() > 0.f && HPSet->GetHealth() < HPSet->GetMaxHealth();

}

bool ATWDEnemyHealer::IsLocationInHealRange(const FVector& Location) const
{
	const float Radius = HealRange->GetScaledSphereRadius();
	return FVector::DistSquared(HealRange->GetComponentLocation(), Location) <= FMath::Square(Radius);
}
