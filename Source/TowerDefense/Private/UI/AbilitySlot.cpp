// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/AbilitySlot.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "AbilitySystem/AttributeSets/TWDManaSet.h"
#include "Player/TWDPlayerState.h"
#include "AbilitySystem/Abilities/Player/PlayerCharacterGameplayAbility.h"
#include "GameplayEffect.h"


void UAbilitySlot::NativeConstruct()
{
    SlotKeyText->SetText(FText::AsNumber(SlotIndex + 1));
    ShowEmptySlot();
    RefreshSlot();
}

void UAbilitySlot::ShowEmptySlot()
{
    DisplayedHandle = FGameplayAbilitySpecHandle();

    AbilityIconImage->SetVisibility(ESlateVisibility::Hidden);
    ManaCostText->SetVisibility(ESlateVisibility::Hidden);
    CooldownText->SetVisibility(ESlateVisibility::Hidden);
}

void UAbilitySlot::RefreshSlot()
{
    ATWDPlayerState* PlayerState = Cast<ATWDPlayerState>(GetOwningPlayerState());

    if (!IsValid(PlayerState)) return;

    UAbilitySystemComponent* ASC = PlayerState->GetAbilitySystemComponent();

    if (!IsValid(ASC)) return;

    FGameplayAbilitySpecHandle AbilityHandle = PlayerState->GetSpellSlotHandle(SlotIndex);
    FGameplayAbilitySpec* Spec = AbilityHandle.IsValid() ? ASC->FindAbilitySpecFromHandle(AbilityHandle) : nullptr;
    UPlayerCharacterGameplayAbility* Ability = Spec ? Cast<UPlayerCharacterGameplayAbility>(Spec->Ability) : nullptr;

    if (!IsValid(Ability))
    {
        if (DisplayedHandle.IsValid())
        {
            ShowEmptySlot();
        }

        return;
    }

    if (DisplayedHandle != AbilityHandle)
    {
        DisplayedHandle = AbilityHandle;
        AbilityIconImage->SetBrushFromTexture(Ability->AbilityIcon);
        AbilityIconImage->SetVisibility(Ability->AbilityIcon ? ESlateVisibility::Visible : ESlateVisibility::Hidden);

        UpdateManaCostText(Ability->GetCostGameplayEffect(), Spec->Level);
    }

    const float SecondsRemaining = ASC->AbilityActorInfo.IsValid() ? Ability->GetCooldownTimeRemaining(ASC->AbilityActorInfo.Get()) : 0.f;
    UpdateCooldownText(SecondsRemaining);
}

void UAbilitySlot::UpdateManaCostText(const UGameplayEffect * CostEffect, int32 AbilityLevel)
{
    float ManaCost = 0.f;

    if (IsValid(CostEffect))
    {
        for (const FGameplayModifierInfo& Modifier : CostEffect->Modifiers)
        {
            if (Modifier.Attribute != UTWDManaSet::GetManaAttribute()) continue;

            float Magnitude = 0.f;

            if (Modifier.ModifierMagnitude.GetStaticMagnitudeIfPossible(AbilityLevel, Magnitude))
            {
                // we do here minus because magnitude will be for example -15 because this is the value from the GameplayEffect, so we can get a positive value
                ManaCost -= Magnitude;
            }
        }
    }

    const FString Message = FString::Printf(TEXT("%.0f MP"), ManaCost);
    ManaCostText->SetText(FText::FromString(Message));
    ManaCostText->SetVisibility(ESlateVisibility::Visible);

}

void UAbilitySlot::UpdateCooldownText(float SecondsRemaining)
{
    if (SecondsRemaining <= 0.f)
    {
        CooldownText->SetVisibility(ESlateVisibility::Hidden);
        return;
    }

    const FString Message = FString::Printf(TEXT("%ds"), FMath::CeilToInt(SecondsRemaining));

    CooldownText->SetText(FText::FromString(Message));
    CooldownText->SetVisibility(ESlateVisibility::Visible);
}
