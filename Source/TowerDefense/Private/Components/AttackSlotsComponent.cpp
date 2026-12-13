// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/AttackSlotsComponent.h"
#include "EnvironmentQuery/EnvQuery.h"
#include "EnvironmentQuery/EnvQueryManager.h"

#include "DrawDebugHelpers.h"

UAttackSlotsComponent::UAttackSlotsComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UAttackSlotsComponent::BeginPlay()
{
	Super::BeginPlay();
	
	AActor* OwnerActor = GetOwner();

	if (!IsValid(OwnerActor)) return;

	if (IsValid(SlotsQuery))
	{
		FEnvQueryRequest RequestMelee(SlotsQuery, OwnerActor);
		const int32 RequestId = RequestMelee.Execute(EEnvQueryRunMode::AllMatching, this, &UAttackSlotsComponent::OnMeleeSlotsGenerated);

		if (RequestId == INDEX_NONE)
		{
			UE_LOG(LogTemp, Warning, TEXT("%s: Requst failed"), *GetNameSafe(OwnerActor));
		}		
	}

	if (IsValid(RangeSlotsQuery))
	{
		FEnvQueryRequest RequestRange(RangeSlotsQuery, OwnerActor);
		const int32 RequestId = RequestRange.Execute(EEnvQueryRunMode::AllMatching, this, &UAttackSlotsComponent::OnRangeSlotsGenerated);

		if (RequestId == INDEX_NONE)
		{
			UE_LOG(LogTemp, Warning, TEXT("%s: Requst failed"), *GetNameSafe(OwnerActor));
		}
	}
}

void UAttackSlotsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UAttackSlotsComponent::OnMeleeSlotsGenerated(TSharedPtr<FEnvQueryResult> Result)
{
	AddGeneratedSlots(Result, false);
}

void UAttackSlotsComponent::OnRangeSlotsGenerated(TSharedPtr<FEnvQueryResult> Result)
{
	AddGeneratedSlots(Result, true);
}

void UAttackSlotsComponent::AddGeneratedSlots(TSharedPtr<FEnvQueryResult> Result, bool bIsSlotRange)
{
	if (!Result.IsValid() || !Result->IsSuccessful())
	{
		return;
	}

	TArray<FVector> SlotLocations;
	Result->GetAllAsLocations(SlotLocations);

	FCollisionQueryParams TraceParams;
	TraceParams.AddIgnoredActor(GetOwner());

	const float TraceAbove = 500.f;
	const float TraceBelow = 1500.f;

	for (FVector Location : SlotLocations)
	{
		const FVector TraceStart = Location + FVector::UpVector * TraceAbove;
		const FVector TraceEnd = Location - FVector::UpVector * TraceBelow;

		FHitResult GroundHit;
		if (!GetWorld()->LineTraceSingleByChannel(GroundHit, TraceStart, TraceEnd, ECC_Visibility, TraceParams))
		{
			DrawDebugLine(GetWorld(), TraceStart, TraceEnd, FColor::Red, false, 10.f);
			continue;
		}

		//Location.Z = SlotWorldZ;
		FSlotInfo SlotInfo;
		SlotInfo.SlotLocations = GroundHit.ImpactPoint;
		SlotInfo.SlotID = SlotAvailabilityList.Num();
		SlotInfo.bIsRangeSlot = bIsSlotRange;
		SlotAvailabilityList.Add(SlotInfo);
	}

	for (const FSlotInfo& Slot : SlotAvailabilityList)
	{
		DrawDebugSphere(GetWorld(), Slot.SlotLocations, 18.f, 12, FColor::Green, false, 5000.f);
	}
}


bool UAttackSlotsComponent::AreSlotsAvailable(bool bWantsRangeSlot)
{
	for (const FSlotInfo& Slot : SlotAvailabilityList)
	{
		if (Slot.bIsRangeSlot == bWantsRangeSlot && !Slot.ReservedBy.IsValid())
		{
			return true;
		}
	}

	return false;
}

bool UAttackSlotsComponent::HasSlotAlreadyReserved(const APawn* PawnToCheck)
{
	for (const FSlotInfo& Slot : SlotAvailabilityList)
	{
		if (!Slot.ReservedBy.IsValid()) continue;

		if (Slot.ReservedBy == PawnToCheck)
		{
			return true;
		}
	}
	return false;
}

bool UAttackSlotsComponent::TryReserveSlotForPawn(APawn* PawnToReserve, bool bWantsRangeSlot,FVector& OutLocation)
{
	if (!IsValid(PawnToReserve))
	{
		//UE_LOG(LogTemp, Warning, TEXT("%s: query-ul pentru sloturi a esuat"), *GetNameSafe(PawnToReserve));
		return false;
	}

	if (HasSlotAlreadyReserved(PawnToReserve))
	{
		for (const FSlotInfo& Slots : SlotAvailabilityList)
		{
			if (!Slots.ReservedBy.IsValid()) continue;

			if (Slots.ReservedBy == PawnToReserve)
			{
				OutLocation = Slots.SlotLocations;
				return true;
			}
		}
	}

	if (!AreSlotsAvailable(bWantsRangeSlot))
	{
		//UE_LOG(LogTemp, Warning, TEXT("No Slots available"));
		return false;
	}
	
	float SmallestDistance = MAX_FLT;
	FVector SlotLocation;
	int32 SlotId = INDEX_NONE;
	

	for (const FSlotInfo& Slot : SlotAvailabilityList)
	{
		if (Slot.bIsRangeSlot != bWantsRangeSlot) continue;
		if (Slot.ReservedBy.IsValid()) continue;

		float DistanceBetweenTargets = FVector::Dist2D(Slot.SlotLocations, PawnToReserve->GetActorLocation());

		if (SmallestDistance > DistanceBetweenTargets)
		{
			SmallestDistance = DistanceBetweenTargets;
			SlotLocation = Slot.SlotLocations;
			SlotId = Slot.SlotID;
		}
	}

	if (SlotId == INDEX_NONE)
	{
		return false;
	
	}

	if (SlotAvailabilityList.IsValidIndex(SlotId) && !SlotAvailabilityList[SlotId].ReservedBy.IsValid())
	{
		SlotAvailabilityList[SlotId].ReservedBy = PawnToReserve;
		OutLocation = SlotLocation;

		return true;
	}

	return false;
}

void UAttackSlotsComponent::ReleaseSlotForPawn(APawn* PawnToRelease)
{
	for (FSlotInfo& Slots : SlotAvailabilityList)
	{
		if (Slots.ReservedBy == PawnToRelease)
		{
			Slots.ReservedBy = nullptr;
			return;
		}
	}
}
