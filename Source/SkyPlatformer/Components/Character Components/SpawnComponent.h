#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SpawnComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam
(
	FOnPlayerFall,
	float, Amount
);

class APlayerCharacter;
class ASpawnPoint;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SKYPLATFORMER_API USpawnComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	USpawnComponent();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Respawn Properties")
	ASpawnPoint* LastSpawnPoint;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Respawn Properties")
	APlayerCharacter* Owner;

	UPROPERTY(BlueprintAssignable)
	FOnPlayerFall OnPlayerFall;

protected:
	virtual void BeginPlay() override;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void SaveSpawnPoint(AActor& OverlappedActor);

	UFUNCTION(BlueprintCallable)
	void SpawnAfterFall();
};