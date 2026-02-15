#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "SkyPlatformer/Enums/EPickupType.h"
#include "SkyPlatformer/Interfaces/IInteractable.h"

#include "Pickup.generated.h"

UCLASS()
class SKYPLATFORMER_API APickup : public AActor, public IIInteractable
{
	GENERATED_BODY()
	
protected:

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* MeshComp;

	UPROPERTY(EditAnywhere)
	USceneComponent* SceneComp;

	/* Varaibles to manage levitate */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Levitate Properties")
	float LevitateSpeed{ 0.f };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Levitate Properties")
	float LevitateHeight{ 0.f };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Levitate Properties")
	float RotateSpeed{ 0.f };

	/* Helper variable used to calculate actor's target location */
	FVector TargetLocation{ FVector::ZeroVector };

	/* Helper variable to manage levitate direction (up/down) */
	bool LevitateUp{ true };

	/* Helper variable to store original, actor location */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup Properties")
	FVector OriginalLocation;

public:	
	APickup();

	/* Pickup type, important for OnPlayerOverlap event */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup Properties")
	EPickupType Type;

protected:
	virtual void BeginPlay() override;

	/* Function to manage actor location and rotation */
	void Levitate(float DeltaTime);

public:	
	virtual void Tick(float DeltaTime) override;

	/* IInteratable interface implementation */
	virtual EPickupType Interact_Implementation() override;
};