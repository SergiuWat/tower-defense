// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "NativeGameplayTags.h"

namespace TWDGameplayTags
{
	namespace Abilities
	{

		UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Abilities_ActivateOnGiven);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Abilities_HitReact);

		namespace Attack
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Abilities_Attack_Light);
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Abilities_Attack_Shoot);

		}

		namespace Block
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Abilities_Block);
		}

		namespace Player
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Abilties_Player_Equip_Hammer);
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Abilities_Player_Equip_Shield);

			namespace Spells
			{
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Abilities_Player_Spells_IceSpikes);
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Abilities_Player_Spells_DarkExplosion);
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Abilities_Player_Spells_EarthProjectile);
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Abilities_Player_Spells_EarthLine);
			}
		}

		namespace Enemies
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Abilities_Enemies_Equip_Sword);
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Abilities_Enemies_Equip_Bow);
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Abilities_Enemies_Heal);
		}
	}

	namespace Cooldowns
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Cooldowns_Enemies_Heal);

		UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Cooldowns_Player_DarkExplosion);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Cooldowns_Player_IceSpikes);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Cooldowns_Player_EarthLine);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Cooldowns_Player_EarthProjectile);
	}

	namespace Event
	{
		namespace Player
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Event_Player_Equip_Hammer);
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Event_Player_Equip_Shield);
		}

		namespace Weapon
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Event_Weapon_MeleeHit);
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Event_Weapon_BowHit);
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Event_Weapon_LaunchProjectile);
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Event_Weapon_Shield_Block);
		}

		UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Event_HitReact);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Event_Death);
	}

	namespace Weapon
	{
		namespace Player
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Weapon_Player_Hammer);
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Weapon_Player_Shield);
		}

		namespace Enemies
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Weapon_Enemies_Sword);
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Weapon_Enemies_Bow);
		}

		namespace Data
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Weapon_Data_Damage);
		}
		
	}

	namespace Enemies
	{
		namespace Data
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Enemies_Data_Xp);
		}
	}

	namespace State
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_State_Death);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_State_Blocking);
	}

	namespace Tower
	{
		namespace Data
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(TWDGameplayTags_Tower_Data_Damage);
		}
		
	}

}
