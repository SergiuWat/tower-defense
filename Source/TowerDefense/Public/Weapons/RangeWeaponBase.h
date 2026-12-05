// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Weapons/WeaponBase.h"
#include "RangeWeaponBase.generated.h"

/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API ARangeWeaponBase : public AWeaponBase
{
	GENERATED_BODY()

public:

	UPROPERTY(EditDefaultsOnly, Category = "WeaponData")
	FName ArrowSocket;
	
};
