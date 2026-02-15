#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DamageComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams
(
	FDealDamage,
	float, DamageValue,
	FVector, Location
);

class APlayerCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SKYPLATFORMER_API UDamageComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage Managment")
	float DamageValue{ 25.f };

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Damage Managment")
	AActor* Owner;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Damage Managment")
	UStaticMeshComponent* OwnerStaticMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Damage Managment")
	APlayerCharacter* Player;

	FTimerHandle DamageTickHandle;

public:	
	UDamageComponent();

	FDealDamage DealDamage;

protected:
	virtual void BeginPlay() override;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION()
	void DetectPlayer
	(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	UFUNCTION()
	void OnEndOverlap
	(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);

	UFUNCTION()
	void ApplyDamage();
};