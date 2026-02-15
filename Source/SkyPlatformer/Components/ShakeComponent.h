#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ShakeComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SKYPLATFORMER_API UShakeComponent : public UActorComponent
{
	GENERATED_BODY()

	/* Pointer to owner (actor) */
	AActor* Owner;

	/* Pointers to actor's other components */
	UStaticMeshComponent* MeshComp;
	UPrimitiveComponent* CollisionComp;

protected:
	/* Properties used to shake actor */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Shake Properties")
	bool bIsUnstable{ false };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shake Properties")
	float ShakeAmplitude{ 0.f };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shake Properties")
	float ShakeFrequency{ 0.f };

	/* Actor's mesh location and rotation before shaking */
	FVector OriginalRelativeLocation;
	FRotator OriginalRelativeRotation;

	/* Variables to manage timers */
	FTimerHandle ShakeHandle;
	FTimerHandle ResetTimer;
	FTimerManager* ShakeManager;

	/* Helper variables to counts number of shakes and time of one shake */
	int32 ShakeCounter{ 0 };
	float ShakeElapsed{ 0.f };

public:	
	UShakeComponent();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/* Function to start shake timer */
	UFUNCTION(BlueprintCallable)
	void StartShaking();

	/* Function managing actor's mesh location and rotation to imitate shaking */
	UFUNCTION()
	void ShakeObstacle();

	/*  */
	UFUNCTION()
	void DropObstacle();

	UFUNCTION()
	void ResetObstacle();

	/* Helper function to find a component in the owning Actor by  */
	UFUNCTION()
	UPrimitiveComponent* SearchComponentByName(FName CompName);
};