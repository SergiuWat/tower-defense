// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GenericTeamAgentInterface.h"
#include "TWDPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class ATWDPlayerCharacter;
class ASpectatorPawn;
class UCameraShakeBase;
struct FInputActionValue;
struct FGameplayTag;
struct FGameplayTagContainer;


UCLASS()
class TOWERDEFENSE_API ATWDPlayerController : public APlayerController, public IGenericTeamAgentInterface
{
	GENERATED_BODY()
	
public:
	ATWDPlayerController();

	// Need for AI this is from IGenericTeamAgentInterface
	virtual FGenericTeamId GetGenericTeamId() const override;

	bool bIsInteractionWindowOpened = false;

	UFUNCTION(BlueprintCallable, Category = "Death")
	void BeginPlayerDeath();

	UFUNCTION(BlueprintCallable, Category = "Death")
	void EnterDeathSpectator();

	void RespawnAfterWave();
	bool IsPlayerDead();

	//
	// Hit IMPACT
	//

	FTimerHandle HitStopTimerHandle;
	float PreviousTimeDilation = 1.f;

	void PlayHitImpact(TSubclassOf<UCameraShakeBase> CameraShake, float ShakeScale, float Duration, float TimeDilation);
	void RestoreTimeDilation();



protected:

	virtual void SetupInputComponent() override;

	virtual void OnPossess(APawn* InPawn) override;

private:
	
	// We need this so the AI can know who is enemy and who is friendly
	FGenericTeamId PlayerCharacterTeamID;

	// Input actions and functions

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> InputMappingContexts;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LightAttackAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> BlockAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> InteractionAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> CloseCurrentWidgetAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> OpenPlayerStatsWidgetAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ActivateFirstAbilityAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ActivateSecondAbilityAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ActivateThirdAbilityAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ActivateFourthAbilityAction;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void Jump();
	void StopJumping();
	void LightAttack();
	void BlockPressed();
	void BlockReleased();
	void OpenInteractionWindow();
	void OpenPlayerStatsWidget();
	void CloseCurrentWidgetWindow();

	void ActivateSpellSlot(int32 SlotIndex);

	void FirstAbilityPressed();
	void SecondAbilityPressed();

	void ThirdAbilityPressed();
	void FourthAbilityPressed();

	void ActivateAbility(const FGameplayTag& AbilityTag);
	void CancelAbilities(const FGameplayTagContainer& CancelAbilitiesTagContainer);

	// Input actions and functions

	UPROPERTY(Transient)
	TObjectPtr<ATWDPlayerCharacter> DeadPlayerCharacter;

	UPROPERTY(Transient)
	TObjectPtr<ASpectatorPawn> DeathSpectator;

	bool bDeathMontageFinished = false;
	bool bRespawnPending = false;

};
