// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/Player/PlayerCharacterGameplayAbility.h"
#include "Character/TWDPlayerCharacter.h"
#include "Player/TWDPlayerController.h"
#include "Components/PlayerCharacterCombatComponent.h"
#include "Kismet/GameplayStatics.h"

ATWDPlayerCharacter* UPlayerCharacterGameplayAbility::GetPlayerCharacterFromActorInfo()
{
	if (!CachedPlayerCharacter.IsValid())
	{
		CachedPlayerCharacter = Cast<ATWDPlayerCharacter>(CurrentActorInfo->AvatarActor);
	}
	return CachedPlayerCharacter.IsValid() ? CachedPlayerCharacter.Get() : nullptr;
}

ATWDPlayerController* UPlayerCharacterGameplayAbility::GetPlayerControllerFromActorInfo()
{
	if (!CachedPlayerController.IsValid())
	{
		CachedPlayerController = Cast<ATWDPlayerController>(CurrentActorInfo->PlayerController);
	}
	return CachedPlayerController.IsValid() ? CachedPlayerController.Get() : nullptr;
}

UPlayerCharacterCombatComponent* UPlayerCharacterGameplayAbility::GetPlayerCombatComponent() const
{
	return GetAvatarActorFromActorInfo() ? GetAvatarActorFromActorInfo()->FindComponentByClass<UPlayerCharacterCombatComponent>() : nullptr;
}

void UPlayerCharacterGameplayAbility::PlayCastSoundAtLocation(const FVector& Location) const
{
	const AActor* Avatar = GetAvatarActorFromActorInfo();
	if (!IsValid(Avatar) || !IsValid(CastSound)) return;

	UGameplayStatics::PlaySoundAtLocation(Avatar, CastSound, Location);
}

void UPlayerCharacterGameplayAbility::PlayAbilityImpact(float ImpactMultiplier)
{
	const FGameplayAbilityActorInfo* ActorInfo = GetCurrentActorInfo();

	if (!ActorInfo) return;

	ATWDPlayerController* Controller = Cast<ATWDPlayerController>(ActorInfo->PlayerController.Get());

	if (!IsValid(Controller)) return;

	Controller->PlayHitImpact(ImpactCameraShake, CameraShakeScale * ImpactMultiplier, HitStopDuration * ImpactMultiplier, HitStopTimeDilation);
}
