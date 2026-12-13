// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/TWDAIController.h"
#include "Navigation/CrowdFollowingComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameplayTagContainer.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "TWDGameplayTags.h"
#include "BrainComponent.h"
#include "Utils/TWDFunctionLibrary.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Kismet/GameplayStatics.h"
#include "Towers/StoneOfLife.h"
#include "Data/AIProfileDataBase.h"
#include "Interfaces/IActorThreatInterface.h"
#include "Interfaces/TowerStateInterface.h"
#include "Components/AttackSlotsComponent.h"
#include "Character/TWDEnemyCharacter.h"
#include "Character/TWDEnemyHealer.h"
#include "AbilitySystem/AttributeSets/TWDHealthSet.h"
#include "EngineUtils.h"
#include "Character/TWDPlayerCharacter.h"
#include "Components/PlayerChasingSlots.h"
#include "Perception/AISense_Sight.h"
#include "Player/TWDPlayerController.h"

#include "TWDDebugHelper.h"

ATWDAIController::ATWDAIController(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UCrowdFollowingComponent>("PathFollowingComponent"))
{
	
	AISenseConfigSight = CreateDefaultSubobject<UAISenseConfig_Sight>("EnemySensConfigSight");
	AISenseConfigSight->DetectionByAffiliation.bDetectEnemies = true;
	AISenseConfigSight->DetectionByAffiliation.bDetectFriendlies = false;
	AISenseConfigSight->DetectionByAffiliation.bDetectNeutrals = false;
	AISenseConfigSight->SightRadius = 5000.f;

	//Enemies will never lose sight of our player i might want to change this
	AISenseConfigSight->LoseSightRadius = 2000.f;

	//i might want to change thiss too but we need to see how it plays out
	AISenseConfigSight->PeripheralVisionAngleDegrees = 90.f;

	EnemyPerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>("EnemyPerceptionComponent");
	EnemyPerceptionComponent->ConfigureSense(*AISenseConfigSight);
	EnemyPerceptionComponent->SetDominantSense(UAISenseConfig_Sight::StaticClass());
	EnemyPerceptionComponent->OnTargetPerceptionUpdated.AddUniqueDynamic(this, &ThisClass::OnEnemyPerceptionUpdated);

	SetGenericTeamId(FGenericTeamId(1));
}

void ATWDAIController::BeginPlay()
{

	Super::BeginPlay();

	if (UCrowdFollowingComponent* CrowdComp = Cast<UCrowdFollowingComponent>(GetPathFollowingComponent()))
	{
		CrowdComp->SetCrowdSimulationState(bEnableDetourCrowdAvoidance ? ECrowdSimulationState::Enabled : ECrowdSimulationState::Disabled);

		switch (DetourCrowdAvoidanceQuality)
		{
		case 1: 
			CrowdComp->SetCrowdAvoidanceQuality(ECrowdAvoidanceQuality::Low);
			break;
		case 2:
			CrowdComp->SetCrowdAvoidanceQuality(ECrowdAvoidanceQuality::Medium);
			break;
		case 3:
			CrowdComp->SetCrowdAvoidanceQuality(ECrowdAvoidanceQuality::Good);
			break;
		case 4:
			CrowdComp->SetCrowdAvoidanceQuality(ECrowdAvoidanceQuality::High);
			break;
		default:
			break;
		}

		CrowdComp->SetAvoidanceGroup(1);
		CrowdComp->SetGroupsToAvoid(1);
		CrowdComp->SetCrowdCollisionQueryRange(CollisionQueryRange);
	}
	
}

void ATWDAIController::OnPossess(APawn* InPawn)
{

	Super::OnPossess(InPawn);

	DeathASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(InPawn);
	if (UAbilitySystemComponent* ASC = DeathASC.Get())
	{
		DeathHandle = ASC->RegisterGameplayTagEvent(TWDGameplayTags::State::TWDGameplayTags_State_Death, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ATWDAIController::OnDeathTagReceived);
		DamageAggroHandle = ASC->GenericGameplayEventCallbacks.FindOrAdd(TWDGameplayTags::Event::TWDGameplayTags_Event_HitReact).AddUObject(this, &ATWDAIController::OnDamagedByPlayer);
	}

	StoneOfLife = Cast<AStoneOfLife>(UGameplayStatics::GetActorOfClass(this, AStoneOfLife::StaticClass()));

	if (!IsValid(AITestProfileDatabase)) return;

	if (IsValid(StoneOfLife))
	{
		AddActorToPosibleTargetsList(StoneOfLife);
	}

	ProfileTest = AITestProfileDatabase->GetAIProfileTest();

	if (!IsValid(BehaviourTree)) return;

	RunBehaviorTree(BehaviourTree);

	if (UBlackboardComponent* BlackboardComponent = GetBlackboardComponent())
	{
		BlackboardComponent->SetValueAsObject(FName("StoneObjective"), StoneOfLife.Get());
		Blackboard->SetValueAsObject(FName("TargetActor"), EvaluateNewTarget());
	}
}

void ATWDAIController::OnUnPossess()
{
	ReleasePlayerEngagement();
	EmptyReservedSlot();

	if (UAbilitySystemComponent* ASC = DeathASC.Get())
	{
		ASC->RegisterGameplayTagEvent(TWDGameplayTags::State::TWDGameplayTags_State_Death, EGameplayTagEventType::NewOrRemoved).Remove(DeathHandle);

		if (FGameplayEventMulticastDelegate* HitDelegate = ASC->GenericGameplayEventCallbacks.Find(TWDGameplayTags::Event::TWDGameplayTags_Event_HitReact))
		{
			HitDelegate->Remove(DamageAggroHandle);
		}
	}

	DamageAggroHandle.Reset();
	DeathHandle.Reset();
	DeathASC.Reset();
	VisiblePlayer.Reset();
	PosibleTargets.Reset();
	bIsRetreatingForHeal = false;

	Super::OnUnPossess();
}

void ATWDAIController::OnEnemyPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!ProfileTest.bConsiderThreatLevel || !IsValid(Actor)) return;

	ATWDPlayerCharacter* Player = Cast<ATWDPlayerCharacter>(Actor);
	
	if (!IsValid(Player)) return;

	UBlackboardComponent* BlackboardComponent = GetBlackboardComponent();

	if (Stimulus.WasSuccessfullySensed())
	{
		VisiblePlayer = Player;
		GetWorldTimerManager().ClearTimer(AggroMemoryTimer);
		GetWorldTimerManager().ClearTimer(DamageAggroTimer);
		LastSeenPlayerLocation = Stimulus.StimulusLocation;
		AddActorToPosibleTargetsList(Player);

		if (BlackboardComponent)
		{
			BlackboardComponent->ClearValue(TEXT("LastKnownPlayerLocation"));
		}

		return;
	}
	
	if (GetWorldTimerManager().IsTimerActive(DamageAggroTimer)) return;

	VisiblePlayer.Reset();
	RemoveActorFromPosibleTargetsList(Player);

	if (!RegisteredPlayer.IsValid() || !BlackboardComponent) return;

	//UE_LOG(LogTemp, Warning, TEXT("------------- LOST AGROOO ------------------"))

	BlackboardComponent->ClearValue(TEXT("TargetActor"));
	BlackboardComponent->ClearValue(TEXT("CanChaseTarget"));

	if (ProfileTest.AggroMemorySeconds <= 0.f)
	{
		ReleasePlayerEngagement();
		return;
	}

	GetWorld()->GetTimerManager().SetTimer(AggroMemoryTimer, this, &ThisClass::ReleasePlayerEngagement, ProfileTest.AggroMemorySeconds, false);
	BlackboardComponent->SetValueAsVector(TEXT("LastKnownPlayerLocation"), LastSeenPlayerLocation);
}

void ATWDAIController::OnDeathTagReceived(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount <= 0) return;

	EmptyReservedSlot();
	ReleasePlayerEngagement();
	VisiblePlayer.Reset();

	if (UBrainComponent* Brain = GetBrainComponent())
	{
		Brain->StopLogic(TEXT("Death"));
	}

	StopMovement();

}

AActor* ATWDAIController::EvaluateNewTarget()
{
	// We want to return from this function if the AI doesnt take into account the threat level
	// this means it will ignore all defences and the player and will only try to reach his objective in this case the stone of life
	if (ProfileTest.bConsiderThreatLevel)
	{
		AActor* BestTarget = SelectNewTarget();
		if (IsValid(BestTarget)) return BestTarget;
	}

	if (ProfileTest.bUseEQSForStructures)
	{
		if (!IsValid(StoneOfLife)) return nullptr;

		if (UAttackSlotsComponent* AttackSlot = StoneOfLife->FindComponentByClass<UAttackSlotsComponent>())
		{
			const ATWDEnemyCharacter* Enemy = Cast<ATWDEnemyCharacter>(GetPawn());

			if (!IsValid(Enemy)) return nullptr;

			if (AttackSlot->HasSlotAlreadyReserved(GetPawn()))
			{
				return StoneOfLife.Get();
			}
			else if (!AttackSlot->AreSlotsAvailable(Enemy->bUseRangeSlots))
			{
				return nullptr;
			}
		}
	}

	return IsValid(StoneOfLife) ? StoneOfLife.Get() : nullptr;
}

ATWDEnemyHealer* ATWDAIController::FindClosestHealer()
{
	ATWDEnemyHealer* ClosestHealer = nullptr;
	double ClosestDistanceSquared = MAX_dbl;

	TArray<AActor*> HealersInWorld;

	UGameplayStatics::GetAllActorsOfClass(this, ATWDEnemyHealer::StaticClass(), HealersInWorld);

	for (int i = 0; i < HealersInWorld.Num(); i++)
	{
		ATWDEnemyHealer* Healer = Cast<ATWDEnemyHealer>(HealersInWorld[i]);

		if (!IsValid(Healer) || Healer == GetPawn()) continue;

		const UAbilitySystemComponent* ASC = Healer->GetAbilitySystemComponent();

		if (!IsValid(ASC) || ASC->HasMatchingGameplayTag(TWDGameplayTags::State::TWDGameplayTags_State_Death)) continue;

		const UTWDHealthSet* HealthSet = ASC->GetSet<UTWDHealthSet>();

		if (!HealthSet || HealthSet->GetHealth() <= 0.f) continue;
	
		const double DistanceSquared = FVector::DistSquared2D(GetPawn()->GetActorLocation(), Healer->GetActorLocation());

		if (DistanceSquared < ClosestDistanceSquared)
		{
			ClosestDistanceSquared = DistanceSquared;
			ClosestHealer = Healer;
		}
	}

	return ClosestHealer;		
}

bool ATWDAIController::UpdateRetreatForHeal()
{
	ATWDEnemyCharacter* Enemy = Cast<ATWDEnemyCharacter>(GetPawn());

	if (ProfileTest.bDisableRetreatForHeal || !IsValid(Enemy) || Enemy->IsA<ATWDEnemyHealer>()) return false;

	UBlackboardComponent* BlackboardComponent = GetBlackboardComponent();

	if (!IsValid(BlackboardComponent)) return false;

	const FName HealerKey("HealerTarget");
	const FName InRangeKey("InHealRange");

	
	ATWDEnemyHealer* ClosestHealer = nullptr;

	const UAbilitySystemComponent* ASC = Enemy->GetAbilitySystemComponent();
	const UTWDHealthSet* HealthSet = IsValid(ASC) ? ASC->GetSet<UTWDHealthSet>() : nullptr;

	if (HealthSet && HealthSet->GetHealth() > 0.f && HealthSet->GetMaxHealth() > 0.f)
	{
		const float HealthRatio = HealthSet->GetHealth() / HealthSet->GetMaxHealth();
		const bool bNeedsHeal = bIsRetreatingForHeal ? HealthRatio < ProfileTest.ResumeCombatHealthRatio : HealthRatio <= ProfileTest.RetreatHealthRatio;

		if (bNeedsHeal)
		{
			ClosestHealer = FindClosestHealer();
		}
	}

	if (!IsValid(ClosestHealer))
	{
		if (bIsRetreatingForHeal)
		{
			bIsRetreatingForHeal = false;
			BlackboardComponent->ClearValue(HealerKey);
			BlackboardComponent->ClearValue(InRangeKey);
		}

		return false;
	}

	const bool bInHealRange = ClosestHealer->CanHealTarget(Enemy);
	bIsRetreatingForHeal = true;

	BlackboardComponent->SetValueAsObject(HealerKey, ClosestHealer);
	BlackboardComponent->SetValueAsBool(InRangeKey, bInHealRange);

	if (bInHealRange) return false;

	if (BlackboardComponent->GetValueAsObject(TEXT("TargetActor")))
	{
		EmptyReservedSlot();
		BlackboardComponent->ClearValue(TEXT("AttackLocation"));
		BlackboardComponent->ClearValue(TEXT("TargetActor"));
	}
	return true;
}

bool ATWDAIController::UpdatePlayerAggroInvestigation()
{

	// we check to see if the player is dead so they can release engagment 
	ATWDPlayerCharacter* PlayerToCheck = VisiblePlayer.Get();

	if (!PlayerToCheck && RegisteredPlayer.IsValid())
	{
		PlayerToCheck = Cast<ATWDPlayerCharacter>(RegisteredPlayer->GetOwner());
	}

	if (PlayerToCheck && !CanTargetPlayer(PlayerToCheck))
	{
		if (RegisteredPlayer.IsValid() || GetWorldTimerManager().IsTimerActive(AggroMemoryTimer))
		{
			ReleasePlayerEngagement();
		}

		return false;
	}

	if (ATWDPlayerCharacter* Player = VisiblePlayer.Get())
	{
		LastSeenPlayerLocation = Player->GetActorLocation();
		return false;
	}

	if (!GetWorld()->GetTimerManager().IsTimerActive(AggroMemoryTimer)) return false;

	UBlackboardComponent* BlackboardComponent = GetBlackboardComponent();

	const ATWDEnemyHealer* Healer = BlackboardComponent ? Cast<ATWDEnemyHealer>(BlackboardComponent->GetValueAsObject(TEXT("HealerTarget"))) : nullptr;

	// we check to see if the enemy has a valid healer target (means that the enemy has to to heal) and if we lost sight of player and trying to go to the last seen location we check to see if that location is in the healer range to heal
	if (!IsValid(BlackboardComponent) || !RegisteredPlayer.IsValid() || (IsValid(Healer) && !Healer->IsLocationInHealRange(LastSeenPlayerLocation)))
	{
		ReleasePlayerEngagement();
		return false;
	}

	return true;
}

void ATWDAIController::ReleasePlayerEngagement()
{
	GetWorld()->GetTimerManager().ClearTimer(AggroMemoryTimer);
	GetWorld()->GetTimerManager().ClearTimer(DamageAggroTimer);
	if (UPlayerChasingSlots* Registry = RegisteredPlayer.Get())
	{
		Registry->ReleaseAttacker(GetPawn());
	}

	RegisteredPlayer.Reset();

	if (UBlackboardComponent* BlackboardComponent = GetBlackboardComponent())
	{
		BlackboardComponent->ClearValue(TEXT("LastKnownPlayerLocation"));
	}

	//UE_LOG(LogTemp, Warning, TEXT("------------- ENEMY LOST ENGAGEMENT ------------------"))
}

bool ATWDAIController::CanTargetPlayer(const ATWDPlayerCharacter* Player)
{
	if (!IsValid(Player)) return false;

	ATWDPlayerController* PlayerController = Cast<ATWDPlayerController>(Player->GetController());
	return IsValid(PlayerController) && !PlayerController->IsPlayerDead();
}

AActor* ATWDAIController::SelectNewTarget()
{
	// if the player has hit the enemy
	if (GetWorldTimerManager().IsTimerActive(DamageAggroTimer) && RegisteredPlayer.IsValid())
	{
		ATWDPlayerCharacter* Player = Cast<ATWDPlayerCharacter>(RegisteredPlayer->GetOwner());

		if (CanTargetPlayer(Player))
		{
			return Player;
		}

		ReleasePlayerEngagement();
	}

	AActor* NewTarget = nullptr;

	// we filter by attackslots if the AI profile is enable
	TArray<AActor*> TargetCandidates = ProfileTest.bUseEQSForStructures ? AttackSlotsFilter(PosibleTargets) : PosibleTargets;

	// we filter the targets by threat
	TargetCandidates = ThreatFilter(TargetCandidates);

	// we filter the targets by distance
	NewTarget = DistanceFilter(TargetCandidates);

	if (ATWDPlayerCharacter* Player = Cast<ATWDPlayerCharacter>(NewTarget))
	{
		if (RegisteredPlayer.IsValid()) return Player;
		UPlayerChasingSlots* PlayerChasingSlots = Player->FindComponentByClass<UPlayerChasingSlots>();

		if (IsValid(PlayerChasingSlots) && PlayerChasingSlots->TryRegisterAttacker(GetPawn()))
		{
			RegisteredPlayer = PlayerChasingSlots;
			return Player;
		}
		
		// we need to filter again if the enemy doesnt have a slot available on the player

		// we filter by attackslots if the AI profile is enable
		TargetCandidates = ProfileTest.bUseEQSForStructures ? AttackSlotsFilter(PosibleTargets) : PosibleTargets;

		TargetCandidates.Remove(Player);

		// we filter the targets by threat
		TargetCandidates = ThreatFilter(TargetCandidates);

		// we filter the targets by distance
		NewTarget = DistanceFilter(TargetCandidates);
	}

	return NewTarget;
}

TArray<AActor*> ATWDAIController::AttackSlotsFilter(const TArray<AActor*> ListToFilter)
{
	TArray<AActor*> TargetCandidates = ListToFilter;

	const ATWDEnemyCharacter* Enemy = Cast<ATWDEnemyCharacter>(GetPawn());
	if (!IsValid(Enemy)) return {};

	for (AActor* Candidate : ListToFilter)
	{
		if (!IsValid(Candidate))
		{
			TargetCandidates.Remove(Candidate);
			continue;
		}

		if (ITowerStateInterface* TowerState = Cast<ITowerStateInterface>(Candidate))
		{
			if (TowerState->GetIsTowerDestroyed())
			{
				TargetCandidates.Remove(Candidate);
			}
		}

		if (UAttackSlotsComponent* AttackSlot = Candidate->FindComponentByClass<UAttackSlotsComponent>())
		{
			if (!AttackSlot->HasSlotAlreadyReserved(GetPawn()) && !AttackSlot->AreSlotsAvailable(Enemy->bUseRangeSlots))
			{
				TargetCandidates.Remove(Candidate);
			}
		}
	}

	return TargetCandidates;
}

TArray<AActor*> ATWDAIController::ThreatFilter(const TArray<AActor*> ListToFilter)
{

	int CurrentThreatLevel = 0;

	TArray<AActor*> TargetCandidates;

	for (AActor* Candidate : ListToFilter)
	{
		if (!IsValid(Candidate)) continue;

		if (const ATWDPlayerCharacter* Player = Cast<ATWDPlayerCharacter>(Candidate))
		{
			if (!CanTargetPlayer(Player)) continue;
		}

		if (ITowerStateInterface* TowerState = Cast<ITowerStateInterface>(Candidate))
		{
			if (TowerState->GetIsTowerDestroyed()) continue;
		}

		if (IIActorThreatInterface* ActorThreatLevel = Cast<IIActorThreatInterface>(Candidate))
		{
			
			if (CurrentThreatLevel < ActorThreatLevel->GetThreatLevel())
			{
				CurrentThreatLevel = ActorThreatLevel->GetThreatLevel();
				TargetCandidates.Reset();
				TargetCandidates.Add(Candidate);
				continue;
			}
			else if(CurrentThreatLevel == ActorThreatLevel->GetThreatLevel())
			{
				TargetCandidates.Add(Candidate);
			}
		}
	}

	return TargetCandidates;
}

AActor* ATWDAIController::DistanceFilter(const TArray<AActor*> ListToFilter)
{
	AActor* PosibileTarget = nullptr;

	if (ListToFilter.Num() <= 0) return PosibileTarget;
	if (ListToFilter.Num() == 1) return ListToFilter[0];

	APawn* OwnerPawn = GetPawn();
	if (!IsValid(OwnerPawn)) return PosibileTarget;

	FVector ActorLocation = OwnerPawn->GetActorLocation();
	float DistanceFromTarget = MAX_flt;

	for (AActor* Candidate : ListToFilter)
	{

		if (ITowerStateInterface* TowerState = Cast<ITowerStateInterface>(Candidate))
		{
			if (TowerState->GetIsTowerDestroyed()) continue;
		}

		if (DistanceFromTarget > FVector::Distance(ActorLocation, Candidate->GetActorLocation()))
		{
			DistanceFromTarget = FVector::Distance(ActorLocation, Candidate->GetActorLocation());
			PosibileTarget = Candidate;
		}
	}
	return PosibileTarget;
}

void ATWDAIController::OnDamagedByPlayer(const FGameplayEventData* Payload)
{
	if (!ProfileTest.bConsiderThreatLevel || !Payload) return;

	UAbilitySystemComponent* SourceASC = Payload->ContextHandle.GetOriginalInstigatorAbilitySystemComponent();

	if (!IsValid(SourceASC)) return;

	ATWDPlayerCharacter* Player = Cast<ATWDPlayerCharacter>(SourceASC->GetAvatarActor());

	if(!CanTargetPlayer(Player)) return;

	if (VisiblePlayer.IsValid()) return;

	if (ProfileTest.AggroMemorySeconds <= 0.f) return;

	UBlackboardComponent* BlackboardComponent = GetBlackboardComponent();

	if (!IsValid(BlackboardComponent)) return;

	if (!RegisteredPlayer.IsValid())
	{
		UPlayerChasingSlots* PlayerSlots = Player->FindComponentByClass<UPlayerChasingSlots>();

		if (!IsValid(PlayerSlots) || !PlayerSlots->TryRegisterAttacker(GetPawn())) return;

		RegisteredPlayer = PlayerSlots;
	}

	GetWorldTimerManager().ClearTimer(AggroMemoryTimer);

	LastSeenPlayerLocation = Player->GetActorLocation();

	BlackboardComponent->ClearValue(TEXT("LastKnownPlayerLocation"));

	GetWorldTimerManager().SetTimer(DamageAggroTimer, this, &ThisClass::OnDamageAggroExpired, ProfileTest.AggroMemorySeconds, false);
}

void ATWDAIController::OnDamageAggroExpired()
{
	if (VisiblePlayer.IsValid()) return;

	if (UBlackboardComponent* BlackboardComponent = GetBlackboardComponent())
	{
		if (RegisteredPlayer.IsValid() && BlackboardComponent->GetValueAsObject(TEXT("TargetActor")) == RegisteredPlayer->GetOwner())
		{
			BlackboardComponent->ClearValue(TEXT("TargetActor"));
			BlackboardComponent->ClearValue(TEXT("CanChaseTarget"));
		}
	}

	ReleasePlayerEngagement();
}


void ATWDAIController::AddActorToPosibleTargetsList(AActor* NewActor)
{
	if (!IsValid(NewActor)) return;

	PosibleTargets.AddUnique(NewActor);
}

void ATWDAIController::RemoveActorFromPosibleTargetsList(AActor* ActorToRemove)
{
	if (!IsValid(ActorToRemove)) return;

	PosibleTargets.Remove(ActorToRemove);
}

void ATWDAIController::EmptyReservedSlot()
{
	if (ProfileTest.bUseEQSForStructures)
	{
		if (UBlackboardComponent* BlackboardComponent = GetBlackboardComponent())
		{
			AActor* CurrentTarget = Cast<AActor>(BlackboardComponent->GetValueAsObject(FName("TargetActor")));
			if (!IsValid(CurrentTarget)) return;

			UAttackSlotsComponent* AttackSlot = CurrentTarget->FindComponentByClass<UAttackSlotsComponent>();
			if (!IsValid(AttackSlot)) return;

			AttackSlot->ReleaseSlotForPawn(GetPawn());
		}
	}	
}

ETeamAttitude::Type ATWDAIController::GetTeamAttitudeTowards(const AActor& Other) const
{

	if (UTWDFunctionLibrary::IsTargetHostile(this, &Other))
	{
		return ETeamAttitude::Hostile;
	}
	return ETeamAttitude::Friendly;
}


bool ATWDAIController::ActivateAbility(const FGameplayTag& AbilityTag)
{
	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn());
	if (!IsValid(ASC)) return false;

	return ASC->TryActivateAbilitiesByTag(AbilityTag.GetSingleTagContainer());

}

void ATWDAIController::CancelAbilities(const FGameplayTagContainer& CancelAbilitiesTagContainer)
{
	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn());
	if (!IsValid(ASC)) return;

	ASC->CancelAbilities(&CancelAbilitiesTagContainer);
}
