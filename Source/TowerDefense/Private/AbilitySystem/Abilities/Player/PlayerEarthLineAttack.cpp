// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/Player/PlayerEarthLineAttack.h"
#include "AbilitySystem/AttributeSets/TWDPlayerStatsSet.h"
#include "AbilitySystemComponent.h"
#include "Character/TWDPlayerCharacter.h"
#include "Components/CapsuleComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "AbilitySystemGlobals.h"
#include "Utils/TWDFunctionLibrary.h"
#include "TWDGameplayTags.h"

#include "DrawDebugHelpers.h"
void UPlayerEarthLineAttack::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ATWDPlayerCharacter* PlayerCharacter = GetPlayerCharacterFromActorInfo();
	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();

	if (!IsValid(SourceASC))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	const UTWDPlayerStatsSet* Stats = SourceASC->GetSet<UTWDPlayerStatsSet>();

	const FRotator AimRotation(0.f, PlayerCharacter->GetControlRotation().Yaw, 0.f);
	const FVector Direction = AimRotation.Vector();
	const float CapsuleHalfHeight = PlayerCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const FVector LineStart = PlayerCharacter->GetActorLocation() - FVector::UpVector * CapsuleHalfHeight;

	const FVector BoxExtent(LineLength * 0.5f, LineWidth * 0.5f, LineHeight * 0.5f);
	const FVector BoxCenter = LineStart + Direction * BoxExtent.X + FVector::UpVector * BoxExtent.Z;

	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	PlayCastSoundAtLocation(LineStart);

	if (IsValid(SpellVFX))
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(PlayerCharacter, SpellVFX, LineStart, AimRotation);
	}

	if (bDrawDebugBox)
	{
		DrawDebugBox(GetWorld(), BoxCenter, BoxExtent, AimRotation.Quaternion(), FColor::Green, false, 2.f, 0, 2.f);
	}

	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));

	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(PlayerCharacter);

	TArray<AActor*> Targets;

	UKismetSystemLibrary::BoxOverlapActorsWithOrientation(PlayerCharacter, BoxCenter, BoxExtent, AimRotation, ObjectTypes, APawn::StaticClass(), ActorsToIgnore, Targets);

	const float Damage = BaseDamage + Stats->GetIntelligence() * DamagePerIntelligence;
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
