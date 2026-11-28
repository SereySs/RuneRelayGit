#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "RelayVitals.generated.h"

UCLASS()
class RUNERELAY_API URelayVitals : public UAttributeSet
{
	GENERATED_BODY()

public:
	URelayVitals();

	virtual void PreAttributeChange(
		const FGameplayAttribute& Attribute, float& NewValue) override;

	virtual void PostAttributeChange(
		const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;

	virtual void PostGameplayEffectExecute(
		const FGameplayEffectModCallbackData& Data) override;

	virtual void GetLifetimeReplicatedProps(
		TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, Category = "Resources")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS_BASIC(URelayVitals, Health)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth, Category = "Resources")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS_BASIC(URelayVitals, MaxHealth)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Mana, Category = "Resources")
	FGameplayAttributeData Mana;
	ATTRIBUTE_ACCESSORS_BASIC(URelayVitals, Mana)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxMana, Category = "Resources")
	FGameplayAttributeData MaxMana;
	ATTRIBUTE_ACCESSORS_BASIC(URelayVitals, MaxMana)

protected:
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Mana(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldValue);

private:
	void ClampResource(const FGameplayAttribute& Attribute, float& NewValue) const;
};