#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpawnPoint.generated.h"

UCLASS()
class SKYPLATFORMER_API ASpawnPoint : public AActor
{
	GENERATED_BODY()
	
public:	
	ASpawnPoint();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn Properties")
	FVector SpawnLocation;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn Properties")
	FRotator SpawnRotation;

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

};