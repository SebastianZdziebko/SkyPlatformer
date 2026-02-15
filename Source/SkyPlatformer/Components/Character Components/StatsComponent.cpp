#include "StatsComponent.h"

UStatsComponent::UStatsComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	Stats.Add(EStat::Speed, 100.f);
	Stats.Add(EStat::Health, 100.f);
	Stats.Add(EStat::MaxHealth, 100.f);
	Stats.Add(EStat::JumpStrength, 100.f);
}

void UStatsComponent::BeginPlay()
{
	Super::BeginPlay();

	BaseStats = Stats;
}

void UStatsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UStatsComponent::ReduceHealth(float Amount) 
{ 
	Stats[EStat::Health] = FMath::Clamp
	(
		Stats[EStat::Health] - Amount,
		0.f,
		Stats[EStat::MaxHealth]
	);

	OnHealthChange.Broadcast();
}

void UStatsComponent::Heal(float Amount)
{
	Stats[EStat::Health] = FMath::Clamp
	(
		Stats[EStat::Health] + Amount,
		0.f,
		Stats[EStat::MaxHealth]
	);

	OnHealthChange.Broadcast();
}

void UStatsComponent::IncreaseStat(EStat StatToIncrease, float Amount) { Stats[StatToIncrease] += Amount; }

void UStatsComponent::DecreaseStat(EStat StatToDecrease, float Amount) { Stats[StatToDecrease] -= Amount; }

void UStatsComponent::ResetEmpoweredStats() 
{ 
	Stats[EStat::Speed] = BaseStats[EStat::Speed];
	Stats[EStat::JumpStrength] = BaseStats[EStat::JumpStrength];
}
