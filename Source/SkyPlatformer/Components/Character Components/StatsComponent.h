#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SkyPlatformer/Enums/EStat.h"

#include "StatsComponent.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHealthChange);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SKYPLATFORMER_API UStatsComponent : public UActorComponent
{
	GENERATED_BODY()

	/* Player's base stats equal to 100.f each */
	TMap<TEnumAsByte<EStat>, float> BaseStats;

public:	
	UStatsComponent();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintAssignable)
	FOnHealthChange OnHealthChange;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	TMap<TEnumAsByte<EStat>, float> Stats;

	UFUNCTION(BlueprintCallable)
	void ReduceHealth(float Amount);

	UFUNCTION(BlueprintCallable)
	void Heal(float Amount);

	UFUNCTION(BlueprintCallable)
	void IncreaseStat(EStat StatToIncrease, float Amount);

	UFUNCTION(BlueprintCallable)
	void DecreaseStat(EStat StatToDecrease, float Amount);

	UFUNCTION(BlueprintCallable)
	void ResetEmpoweredStats();
};
