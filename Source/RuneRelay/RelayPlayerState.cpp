#include "RelayPlayerState.h"

#include "AbilitySystemComponent.h"
#include "RelayVitals.h"

ARelayPlayerState::ARelayPlayerState()
{
	AbilitySystem = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystem"));
	AbilitySystem->SetIsReplicated(true);
	AbilitySystem->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	Vitals = CreateDefaultSubobject<URelayVitals>(TEXT("Vitals"));

	SetNetUpdateFrequency(30.f);
}

UAbilitySystemComponent* ARelayPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystem;
}