// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/Player/PlayerAreaDamage.h"
#include "Character/TWDPlayerCharacter.h"
#include "AbilitySystemComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "TWDGameplayTags.h"
#include "Utils/TWDFunctionLibrary.h"
#include "AbilitySystem/AttributeSets/TWDPlayerStatsSet.h"
#include "Components/CapsuleComponent.h"
#include "AbilitySystemGlobals.h"

#include "DrawDebugHelpers.h"

void UPlayerAreaDamage::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ATWDPlayerCharacter* PlayerCharacter = GetPlayerCharacterFromActorInfo();
	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();
	
	if (!IsValid(SourceASC))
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

	const FVector Origin = PlayerCharacter->GetActorLocation();

	PlayCastSoundAtLocation(Origin);
	//DrawDebugSphere(GetWorld(), Origin, Radius, 32, FColor::Green, false, 2.f, 0, 2.f);
	const float Damage = BaseDamage + Stats->GetIntelligence() * DamagePerIntelligence;

	if (IsValid(SpellVFX))
	{
		const float HalfHeight = PlayerCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		const FVector FeetLocation = Origin - FVector::UpVector * HalfHeight;
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(PlayerCharacter, SpellVFX, FeetLocation);
	}

	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));

	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(PlayerCharacter);

	TArray<AActor*> Targets;

	UKismetSystemLibrary::SphereOverlapActors(PlayerCharacter, Origin, Radius, ObjectTypes, APawn::StaticClass(), ActorsToIgnore, Targets);

	const FGameplayTag& DamageTag = TWDGameplayTags::Weapon::Data::TWDGameplayTags_Weapon_Data_Damage;

	for (AActor* Target : Targets)
	{
		if (!IsValid(Target) || !UTWDFunctionLibrary::IsTargetHostile(PlayerCharacter, Target)) continue;

		UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Target);

		if (!IsValid(TargetASC)) continue;

		TrySendGameplayEffectToActor(TargetASC, FGameplayEffectContextHandle(), DamageEffectClass, DamageTag, Damage);
	}

	PlayAbilityImpact();

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
