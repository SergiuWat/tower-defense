// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/TWDPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/Character.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayTagContainer.h"
#include "UI/TWDHud.h"
#include "Player/TWDPlayerState.h"
#include "Character/TWDPlayerCharacter.h"
#include "GameMods/TWDGameModeBase.h"
#include "GameFramework/SpectatorPawn.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Camera/CameraShakeBase.h"
#include "Camera/PlayerCameraManager.h"
#include "Kismet/GameplayStatics.h"

#include "TWDGameplayTags.h"

ATWDPlayerController::ATWDPlayerController()
{
	PlayerCharacterTeamID = FGenericTeamId(0);
}

FGenericTeamId ATWDPlayerController::GetGenericTeamId() const
{
	return PlayerCharacterTeamID;
}

void ATWDPlayerController::BeginPlayerDeath()
{
	if (IsPlayerDead()) return;

	DeadPlayerCharacter = Cast<ATWDPlayerCharacter>(GetPawn());

	if (!IsValid(DeadPlayerCharacter)) return;

	bDeathMontageFinished = false;
	bRespawnPending = false;

	DeadPlayerCharacter->GetCharacterMovement()->StopMovementImmediately();
	DeadPlayerCharacter->GetCharacterMovement()->DisableMovement();
	DeadPlayerCharacter->SetActorEnableCollision(false);
}

void ATWDPlayerController::EnterDeathSpectator()
{
	if (!IsPlayerDead() || bDeathMontageFinished) return;

	bDeathMontageFinished = true;

	const ATWDGameModeBase* GameMode = GetWorld()->GetAuthGameMode<ATWDGameModeBase>();

	if (!IsValid(GameMode)) return;

	if (GameMode->GetWaveState() == EWaveState::Preparation || bRespawnPending)
	{
		RespawnAfterWave();
		return;
	}

	const FVector CameraLocation = PlayerCameraManager ? PlayerCameraManager->GetCameraLocation() : DeadPlayerCharacter->GetActorLocation();
	const FRotator CameraRotation = GetControlRotation();

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	DeathSpectator = GetWorld()->SpawnActor<ASpectatorPawn>(ASpectatorPawn::StaticClass(), CameraLocation, CameraRotation, Params);

	if (!IsValid(DeathSpectator)) return;

	DeadPlayerCharacter->GetMesh()->SetHiddenInGame(true, true);
	Possess(DeathSpectator);
	SetControlRotation(CameraRotation);
	SetViewTarget(DeathSpectator);
}

void ATWDPlayerController::RespawnAfterWave()
{
	if (!IsPlayerDead()) return;

	ATWDGameModeBase* GameMode = GetWorld()->GetAuthGameMode<ATWDGameModeBase>();
	ATWDPlayerState* TWDPlayerState = GetPlayerState<ATWDPlayerState>();

	if (!IsValid(GameMode) || !IsValid(TWDPlayerState)) return;
	if (GameMode->GetWaveState() == EWaveState::Defeat) return;

	if (!bDeathMontageFinished)
	{
		bRespawnPending = true;
		return;
	}

	ATWDPlayerCharacter* CharacterToRestore = DeadPlayerCharacter.Get();

	// we spawn the player at the player start
	if (AActor* Start = GameMode->FindPlayerStart(this))
	{
		CharacterToRestore->SetActorLocationAndRotation(Start->GetActorLocation(), Start->GetActorRotation(), false, nullptr, ETeleportType::TeleportPhysics);
		SetControlRotation(Start->GetActorRotation());
	}

	if (GetPawn() != CharacterToRestore)
	{
		Possess(CharacterToRestore);
	}

	TWDPlayerState->RestoreResourcesAfterDeath();
	CharacterToRestore->GetMesh()->SetHiddenInGame(false, true);
	CharacterToRestore->SetActorEnableCollision(true);
	CharacterToRestore->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	SetViewTarget(CharacterToRestore);

	if (IsValid(DeathSpectator))
	{
		DeathSpectator->Destroy();
		DeathSpectator = nullptr;
	}

	DeadPlayerCharacter = nullptr;
	bDeathMontageFinished = false;
	bRespawnPending = false;
}

bool ATWDPlayerController::IsPlayerDead()
{
	return IsValid(DeadPlayerCharacter);
}

void ATWDPlayerController::PlayHitImpact(TSubclassOf<UCameraShakeBase> CameraShake, float ShakeScale, float Duration, float TimeDilation)
{
	if (IsValid(PlayerCameraManager) && CameraShake)
	{
		PlayerCameraManager->StartCameraShake(CameraShake, ShakeScale);
	}

	if (GetWorldTimerManager().IsTimerActive(HitStopTimerHandle)) return;
	if (Duration <= 0.f) return;

	PreviousTimeDilation = UGameplayStatics::GetGlobalTimeDilation(this);

	const float Dilation = FMath::Clamp(TimeDilation, 0.01f, 1.f);

	if (PreviousTimeDilation <= Dilation) return;

	UGameplayStatics::SetGlobalTimeDilation(this, Dilation);

	GetWorldTimerManager().SetTimer(HitStopTimerHandle, this, &ATWDPlayerController::RestoreTimeDilation, Duration * Dilation, false);
}

void ATWDPlayerController::RestoreTimeDilation()
{
	UGameplayStatics::SetGlobalTimeDilation(this, PreviousTimeDilation);
}


#pragma region Inputs

void ATWDPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!IsValid(InputSubsystem)) return;

	InputSubsystem->AddMappingContext(InputMappingContexts, 0);

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (!IsValid(EnhancedInputComponent)) return;

	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ThisClass::Jump);
	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ThisClass::StopJumping);
	EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ThisClass::Move);
	EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ThisClass::Look);
	EnhancedInputComponent->BindAction(LightAttackAction, ETriggerEvent::Triggered, this, &ThisClass::LightAttack);
	EnhancedInputComponent->BindAction(BlockAction, ETriggerEvent::Started, this, &ThisClass::BlockPressed);
	EnhancedInputComponent->BindAction(BlockAction, ETriggerEvent::Completed, this, &ThisClass::BlockReleased);
	EnhancedInputComponent->BindAction(InteractionAction, ETriggerEvent::Started, this, &ThisClass::OpenInteractionWindow);
	EnhancedInputComponent->BindAction(CloseCurrentWidgetAction, ETriggerEvent::Started, this, &ThisClass::CloseCurrentWidgetWindow);
	EnhancedInputComponent->BindAction(OpenPlayerStatsWidgetAction, ETriggerEvent::Started, this, &ThisClass::OpenPlayerStatsWidget);

	EnhancedInputComponent->BindAction(ActivateFirstAbilityAction, ETriggerEvent::Started, this, &ThisClass::FirstAbilityPressed);
	EnhancedInputComponent->BindAction(ActivateSecondAbilityAction, ETriggerEvent::Started, this, &ThisClass::SecondAbilityPressed);
	EnhancedInputComponent->BindAction(ActivateThirdAbilityAction, ETriggerEvent::Started, this, &ThisClass::ThirdAbilityPressed);
	EnhancedInputComponent->BindAction(ActivateFourthAbilityAction, ETriggerEvent::Started, this, &ThisClass::FourthAbilityPressed);

}

void ATWDPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	ATWDHud* HUD = Cast<ATWDHud>(GetHUD());
	if (IsValid(HUD))
	{
		HUD->TryInitializeOverlay();
	}

}

void ATWDPlayerController::Move(const FInputActionValue& Value)
{
	if (!IsValid(GetPawn())) return;

	const FVector2D MovementVector = Value.Get<FVector2D>();

	// Find which way is forward
	const FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	GetPawn()->AddMovementInput(ForwardDirection, MovementVector.Y);
	GetPawn()->AddMovementInput(RightDirection, MovementVector.X);
}

void ATWDPlayerController::Look(const FInputActionValue & Value)
{
	const FVector2D LookAxisVector = Value.Get<FVector2D>();

	AddYawInput(LookAxisVector.X);
	AddPitchInput(LookAxisVector.Y);
}

void ATWDPlayerController::Jump()
{
	if (!IsValid(GetCharacter())) return;

	GetCharacter()->Jump();
}

void ATWDPlayerController::StopJumping()
{
	if (!IsValid(GetCharacter())) return;

	GetCharacter()->StopJumping();
}

void ATWDPlayerController::LightAttack()
{
	ActivateAbility(TWDGameplayTags::Abilities::Attack::TWDGameplayTags_Abilities_Attack_Light);
}

void ATWDPlayerController::BlockPressed()
{
	ActivateAbility(TWDGameplayTags::Abilities::Block::TWDGameplayTags_Abilities_Block);
}


void ATWDPlayerController::BlockReleased()
{
	FGameplayTagContainer BlockTags;
	BlockTags.AddTag(TWDGameplayTags::Abilities::Block::TWDGameplayTags_Abilities_Block);
	CancelAbilities(BlockTags);
}

void ATWDPlayerController::OpenInteractionWindow()
{	
	// open the UI from the HUD (will create a function there for that)
	ATWDHud* HUD = Cast<ATWDHud>(GetHUD());

	if (IsValid(HUD))
	{
		HUD->OpenInteractionWindow(!bIsInteractionWindowOpened);
	}
}

void ATWDPlayerController::OpenPlayerStatsWidget()
{
	ATWDHud* HUD = Cast<ATWDHud>(GetHUD());

	if (IsValid(HUD))
	{
		HUD->TogglePlayerStats();
	}
}

void ATWDPlayerController::CloseCurrentWidgetWindow()
{
	ATWDHud* HUD = Cast<ATWDHud>(GetHUD());

	if (!IsValid(HUD)) return;

	if (HUD->IsPlayerStatsOpen())
	{
		HUD->TogglePlayerStats();
	}
	else if (bIsInteractionWindowOpened)
	{
		HUD->OpenInteractionWindow(false);
	}
}

void ATWDPlayerController::ActivateSpellSlot(int32 SlotIndex)
{
	ATWDPlayerState* TWDPlayerState = GetPlayerState<ATWDPlayerState>();
	if (!IsValid(TWDPlayerState)) return;

	UAbilitySystemComponent* ASC = TWDPlayerState->GetAbilitySystemComponent();
	if (!IsValid(ASC)) return;

	const FGameplayAbilitySpecHandle Handle = TWDPlayerState->GetSpellSlotHandle(SlotIndex);
	if (Handle.IsValid())
	{
		ASC->TryActivateAbility(Handle);
	}
}

void ATWDPlayerController::FirstAbilityPressed()
{
	ActivateSpellSlot(0);
}

void ATWDPlayerController::SecondAbilityPressed()
{
	ActivateSpellSlot(1);
}

void ATWDPlayerController::ThirdAbilityPressed()
{
	ActivateSpellSlot(2);
}

void ATWDPlayerController::FourthAbilityPressed()
{
	ActivateSpellSlot(3);
}


void ATWDPlayerController::ActivateAbility(const FGameplayTag& AbilityTag)
{
	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn());
	if (!IsValid(ASC)) return;

	ASC->TryActivateAbilitiesByTag(AbilityTag.GetSingleTagContainer());
	
}

void ATWDPlayerController::CancelAbilities(const FGameplayTagContainer& CancelAbilitiesTagContainer)
{
	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn());
	if (!IsValid(ASC)) return;

	ASC->CancelAbilities(&CancelAbilitiesTagContainer);
}

#pragma endregion 