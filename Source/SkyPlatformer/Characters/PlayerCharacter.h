#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

#include "SkyPlatformer/Enums/EPickupType.h"

#include "PlayerCharacter.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMobilityChange);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPointPickup);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPowerUpEnd);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFallFromWorld);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGameWin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGameLose);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam
(
	FOnPickPowerUp,
	EPickupType, 
	Type
);

class UStatsComponent;
class UDamageComponent;
class USpawnComponent;
class ASpawnPoint;

UCLASS()
class SKYPLATFORMER_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY()
	UCharacterMovementComponent* MovementComp;

	UPROPERTY()
	UCapsuleComponent* CollisionComp;

	APlayerController* PlayerController;

	TArray<UMaterialInterface*> OriginalMaterials;

	/* Timers handle */
	FTimerHandle PowerUpTimerHandle;
	FTimerHandle DamageCooldownHandle;
	FTimerHandle SingleBlinkHandle;
	FTimerHandle BlinkingHandle;

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USkeletalMeshComponent* MeshComp;

	UPROPERTY(BlueprintAssignable)
	FOnPickPowerUp OnPickPowerUp;

	UPROPERTY(BlueprintAssignable)
	FOnPowerUpEnd OnPowerupEnd;

	UPROPERTY(BlueprintAssignable)
	FOnMobilityChange OnMobilityChange;

	UPROPERTY(BlueprintAssignable)
	FOnPointPickup OnPointPickup;

	UPROPERTY(BlueprintAssignable)
	FOnGameWin OnGameWin;

	UPROPERTY(BlueprintAssignable)
	FOnGameLose OnGameLose;

public:
	APlayerCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStatsComponent* StatsComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USpawnComponent* SpawnComp;

	/* Whether the player can take damage (set false to make them invulnerable) */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Player Properties")
	bool bCanTakeDamage{ true };

	/* True if the player can pick up a power up, false while player already have active power up. */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Player Properties")
	bool bCanPickupPowerUp{ true };

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Player Properties")
	bool bFallingFromWorld{ false };

	/* Player's currently active power up (None if no power up is active) */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Player Properties")
	EPickupType ActivePickup{ EPickupType::None };

	/* Player's currently score */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Player Properties")
	int32 Score{ 0 };

	/* Player's currently score */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Player Properties")
	int32 MaxScore{ 0 };

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Player Properties|Jump")
	float LengthMultiplier{ 400.f };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player Properties|Knockback")
	float KnockbackStrength{ 1000.f };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player Properties|Knockback")
	float KnockbackHeight{ 300.f };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player Properties|Blink")
	UMaterialInterface* BlinkMaterial;

	UPROPERTY(BlueprintAssignable)
	FOnFallFromWorld OnFallFromWorld;

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION()
	void ObjectInteraction
	(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	UFUNCTION()
	void OnDamageTaken(float Value, FVector ObstacleLocation);

	UFUNCTION()
	void ApplyKnockbacK(FVector& ObstacleLocation);

	UFUNCTION()
	void ResetCanTakeDamage();

	UFUNCTION()
	void TurnOffPowerUp();

	UFUNCTION()
	void StartBlink();

	UFUNCTION()
	void RestoreMaterials();

};