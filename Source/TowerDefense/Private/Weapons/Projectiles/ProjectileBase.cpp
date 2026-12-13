// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapons/Projectiles/ProjectileBase.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/BoxComponent.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystemComponent.h"
#include "TWDGameplayTags.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "AbilitySystemGlobals.h"
#include "Utils/TWDFunctionLibrary.h"

AProjectileBase::AProjectileBase()
{
	PrimaryActorTick.bCanEverTick = false;

	ProjectileCollision = CreateDefaultSubobject<UBoxComponent>("ProjectileCollision");
	SetRootComponent(ProjectileCollision);

	ProjectileCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ProjectileCollision->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);

	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>("ProjectileMesh");
	ProjectileMesh->SetupAttachment(GetRootComponent());
	ProjectileMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>("Projectile Movement Component");
	ProjectileMovement->SetAutoActivate(false);

	FlightVFXComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("FlightVFXComponent"));
	FlightVFXComponent->SetupAttachment(ProjectileCollision);
	FlightVFXComponent->SetAutoActivate(false);

}


void AProjectileBase::BeginPlay()
{
	Super::BeginPlay();
	
	ProjectileCollision->OnComponentBeginOverlap.AddDynamic(this, &AProjectileBase::OnOverlapBegin);	
}

void AProjectileBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	APawn* Shooter = GetInstigator();
	
	if (!IsValid(Shooter) || !IsValid(OtherActor) || OtherActor == Shooter) return;
	if (!UTWDFunctionLibrary::IsTargetHostile(GetInstigator(), OtherActor)) return;
	//UE_LOG(LogTemp, Warning, TEXT("InOnOverlapBegin after cast to the interface"));

	UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OtherActor);
	UAbilitySystemComponent* SourceASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Shooter);

	if (!IsValid(TargetASC) || !IsValid(SourceASC) || !IsValid(DamageEffectClass))
	{
		Destroy();
		return;
	}

	FGameplayEffectContextHandle ContextHandle;

	ContextHandle = SourceASC->MakeEffectContext();
	ContextHandle.AddSourceObject(this);

	FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DamageEffectClass, 1, ContextHandle);

	if (!SpecHandle.IsValid()) return;

	//UE_LOG(LogTemp, Warning, TEXT("After SpecHandle"))	

	const FGameplayTag& DamageTag = TWDGameplayTags::Weapon::Data::TWDGameplayTags_Weapon_Data_Damage;
	SpecHandle.Data->SetSetByCallerMagnitude(DamageTag, Damage);

	SourceASC->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), TargetASC);


	const FVector ImpactLocation = bFromSweep ? FVector(SweepResult.ImpactPoint) : GetActorLocation();

	if (IsValid(ImpactVFX))
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactVFX, ImpactLocation);
	}

	Destroy();

}

void AProjectileBase::LaunchToward(const FVector& AimLocation)
{
	const FVector Direction = (AimLocation - GetActorLocation()).GetSafeNormal();

	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	FRotator FixedRotation = GetActorRotation();
	FixedRotation.Yaw = -180.f;
	SetActorRotation(FixedRotation);
	ProjectileCollision->IgnoreActorWhenMoving(GetInstigator(), true);

	if (FlightVFXComponent->GetAsset())
	{
		FlightVFXComponent->Activate(true);
	}

	ProjectileCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ProjectileCollision->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);
	ProjectileCollision->SetCollisionResponseToChannel(ECollisionChannel::ECC_GameTraceChannel1, ECollisionResponse::ECR_Overlap);
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->Velocity = Direction * LaunchSpeed;
	ProjectileMovement->Activate();
	SetLifeSpan(5.f);
}
