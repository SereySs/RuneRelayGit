#include "RelayVitals.h"

#include "GameFramework/Actor.h"
#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"

URelayVitals::URelayVitals()
{
    InitMaxHealth(100.f);
    InitHealth(100.f);
    InitMaxMana(100.f);
    InitMana(100.f);
}

void URelayVitals::ClampResource(
    const FGameplayAttribute& Attribute, float& NewValue) const
{
    if (Attribute == GetMaxHealthAttribute() || Attribute == GetMaxManaAttribute())
    {
        NewValue = FMath::Max(0.f, NewValue);
    }
    else if (Attribute == GetHealthAttribute())
    {
        NewValue = FMath::Clamp(NewValue, 0.f, FMath::Max(0.f, GetMaxHealth()));
    }
    else if (Attribute == GetManaAttribute())
    {
        NewValue = FMath::Clamp(NewValue, 0.f, FMath::Max(0.f, GetMaxMana()));
    }
}

void URelayVitals::PreAttributeChange(
    const FGameplayAttribute& Attribute, float& NewValue)
{
    Super::PreAttributeChange(Attribute, NewValue);
    ClampResource(Attribute, NewValue);
}

void URelayVitals::PostGameplayEffectExecute(
    const FGameplayEffectModCallbackData& Data)
{
    Super::PostGameplayEffectExecute(Data);

    const FGameplayAttribute& Attribute = Data.EvaluatedData.Attribute;
    const float BaseValue = Data.Target.GetNumericAttributeBase(Attribute);
    float ClampedValue = BaseValue;
    ClampResource(Attribute, ClampedValue);

    if (BaseValue != ClampedValue)
    {
        Data.Target.SetNumericAttributeBase(Attribute, ClampedValue);
    }
}

void URelayVitals::PostAttributeChange(
    const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
    Super::PostAttributeChange(Attribute, OldValue, NewValue);

    const AActor* Owner = GetOwningActor();
    if (!Owner || !Owner->HasAuthority())
    {
        return;
    }

    if (Attribute == GetMaxHealthAttribute() && Health.GetBaseValue() > NewValue)
    {
        SetHealth(NewValue);
    }
    else if (Attribute == GetMaxManaAttribute() && Mana.GetBaseValue() > NewValue)
    {
        SetMana(NewValue);
    }
}

void URelayVitals::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME_CONDITION_NOTIFY(URelayVitals, Health, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(URelayVitals, MaxHealth, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(URelayVitals, Mana, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(URelayVitals, MaxMana, COND_None, REPNOTIFY_Always);
}

void URelayVitals::OnRep_Health(const FGameplayAttributeData& OldValue)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(URelayVitals, Health, OldValue);
}

void URelayVitals::OnRep_MaxHealth(const FGameplayAttributeData& OldValue)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(URelayVitals, MaxHealth, OldValue);
}

void URelayVitals::OnRep_Mana(const FGameplayAttributeData& OldValue)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(URelayVitals, Mana, OldValue);
}

void URelayVitals::OnRep_MaxMana(const FGameplayAttributeData& OldValue)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(URelayVitals, MaxMana, OldValue);
}