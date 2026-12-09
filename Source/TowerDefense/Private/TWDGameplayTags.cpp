// Fill out your copyright notice in the Description page of Project Settings.


#include "TWDGameplayTags.h"

namespace TWDGameplayTags
{
	namespace Abilities
	{

		UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Abilities_ActivateOnGiven, "TWDGameplayTags.Abilities.ActivateOnGiven");
		UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Abilities_HitReact, "TWDGameplayTags.Abilities.HitReact");

		namespace Attack
		{
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Abilities_Attack_Light, "TWDGameplayTags.Abilities.Attack.Light");
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Abilities_Attack_Shoot, "TWDGameplayTags.Abilities.Attack.Shoot");
	
		}

		namespace Block
		{
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Abilities_Block, "TWDGameplayTags.Abilities.Block");
		}

		namespace Player
		{
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Abilties_Player_Equip_Hammer, "TWDGameplayTags.Abilities.Player.Equip.Hammer");
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Abilities_Player_Equip_Shield, "TWDGameplayTags.Abilities.Player.Equip.Shield");

			namespace Spells
			{
				UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Abilities_Player_Spells_IceSpikes, "TWDGameplayTags.Abilities.Player.Spells.IceSpikes");
				UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Abilities_Player_Spells_DarkExplosion, "TWDGameplayTags.Abilities.Player.Spells.DarkExplosion");
				UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Abilities_Player_Spells_EarthProjectile, "TWDGameplayTags.Abilities.Player.Spells.EarthProjectile");
				UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Abilities_Player_Spells_EarthLine, "TWDGameplayTags.Abilities.Player.Spells.EarthLine");
			}
		}

		namespace Enemies
		{
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Abilities_Enemies_Equip_Sword, "TWDGameplayTags.Abilities.Enemies.Equip.Sword");
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Abilities_Enemies_Equip_Bow, "TWDGameplayTags.Abilities.Enemies.Equip.Bow");
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Abilities_Enemies_Heal, "TWDGameplayTags.Abilities.Enemies.Heal");
		}
	}

	namespace Cooldowns
	{
		UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Cooldowns_Enemies_Heal, "TWDGameplayTags.Cooldowns.Enemies.Heal");

		UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Cooldowns_Player_DarkExplosion, "TWDGameplayTags.Cooldowns.Player.DarkExplosion");
		UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Cooldowns_Player_IceSpikes, "TWDGameplayTags.Cooldowns.Player.IceSpikes");
		UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Cooldowns_Player_EarthLine, "TWDGameplayTags.Cooldowns.Player.EarthLine");
		UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Cooldowns_Player_EarthProjectile, "TWDGameplayTags.Cooldowns.Player.EarthProjectile");
	}

	namespace Event
	{
		namespace Player
		{
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Event_Player_Equip_Hammer, "TWDGameplayTags.Event.Player.Equip.Hammer");
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Event_Player_Equip_Shield, "TWDGameplayTags.Event.Player.Equip.Shield");
		}

		namespace Weapon
		{
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Event_Weapon_MeleeHit, "TWDGameplayTags.Event.Weapon.MeleeHit");
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Event_Weapon_BowHit, "TWDGameplayTags.Event.Weapon.BowHit");
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Event_Weapon_LaunchProjectile, "TWDGameplayTags.Event.Weapon.LaunchProjectile");
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Event_Weapon_Shield_Block, "TWDGameplayTags.Event.Weapon.Shield.Block");
		}

		UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Event_HitReact, "TWDGameplayTags.Event.HitReact");
		UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Event_Death, "TWDGameplayTags.Event.Death");
	}

	namespace Weapon
	{
		namespace Player
		{
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Weapon_Player_Hammer, "TWDGameplayTags.Weapon.Player.Hammer");
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Weapon_Player_Shield, "TWDGameplayTags.Weapon.Player.Shield");
		}

		namespace Enemies
		{
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Weapon_Enemies_Sword, "TWDGameplayTags.Weapon.Enemies.Sword");
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Weapon_Enemies_Bow, "TWDGameplayTags.Weapon.Enemies.Bow");
		}

		namespace Data
		{
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Weapon_Data_Damage, "TWDGameplayTags.Weapon.Data.Damage");
		}
	}

	namespace Enemies
	{
		namespace Data
		{
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Enemies_Data_Xp, "TWDGameplayTags.Enemies.Data.Xp");
		}
	}

	namespace State
	{
		UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_State_Death, "TWDGameplayTags.State.Death");
		UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_State_Blocking, "TWDGameplayTags.State.Blocking");
	}

	namespace Tower
	{
		namespace Data
		{
			UE_DEFINE_GAMEPLAY_TAG(TWDGameplayTags_Tower_Data_Damage, "TWDGameplayTags.Tower.Data.Damage");
		}

	}
}