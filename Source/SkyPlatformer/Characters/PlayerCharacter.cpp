#include "PlayerCharacter.h"

#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/RootMotionSource.h"
#include "Templates/SharedPointer.h"    

#include "SkyPlatformer/Components/Character Components/StatsComponent.h"
#include "SkyPlatformer/Components/Character Components/SpawnComponent.h"
#include "SkyPlatformer/Interfaces/IInteractable.h"

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	StatsComp = CreateDefaultSubobject<UStatsComponent>(TEXT("StatsComp"));

	SpawnComp = CreateDefaultSubobject<USpawnComponent>(TEXT("SpawnComp"));

	MovementComp = FindComponentByClass<UCharacterMovementComponent>();

	CollisionComp = FindComponentByClass<UCapsuleComponent>();

	MeshComp = FindComponentByClass<USkeletalMeshComponent>();
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	MeshComp->SetCollisionResponseToAllChannels(ECR_Overlap);
	MeshComp->SetGenerateOverlapEvents(true);

	if (Cast<APlayerController>(GetController()))
		PlayerController = Cast<APlayerController>(GetController());

	MeshComp->OnComponentBeginOverlap.AddDynamic(this, &APlayerCharacter::ObjectInteraction);
	SpawnComp->OnPlayerFall.AddDynamic(StatsComp, &UStatsComponent::ReduceHealth);

	OriginalMaterials = MeshComp->GetMaterials();
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(GetActorLocation().Z <= -450.f && !bFallingFromWorld)
	{
		bFallingFromWorld = true;
		OnFallFromWorld.Broadcast();
	}
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void APlayerCharacter::ObjectInteraction
(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	if (!OtherActor) return;

	if (OtherActor->GetClass()->ImplementsInterface(UIInteractable::StaticClass()))
	{
		EPickupType PickupType = IIInteractable::Execute_Interact(OtherActor);

		switch (PickupType)
		{
		case EPickupType::Points:
		{
			Score++;

			OtherActor->Destroy();

			OnPointPickup.Broadcast();

			break;
		}
		case EPickupType::HealthUp:
		{
			float HealAmount = 25.f;

			StatsComp->IncreaseStat(EStat::Health, HealAmount);

			break;
		}
		case EPickupType::MobilityUp:
		{
			if (!bCanPickupPowerUp) return;

			float SpeedUp = 200.f;
			float JumpUp = 50.f;

			ActivePickup = PickupType;
			bCanPickupPowerUp = false;

			StatsComp->IncreaseStat(EStat::Speed, SpeedUp);
			StatsComp->IncreaseStat(EStat::JumpStrength, JumpUp);

			OnMobilityChange.Broadcast();
			OnPickPowerUp.Broadcast(PickupType);

			OtherActor->Destroy();

			break;
		}
		case EPickupType::Immortal:
		{
			if (!bCanPickupPowerUp) return;

			ActivePickup = PickupType;
			bCanTakeDamage = false;
			bCanPickupPowerUp = false;

			OnPickPowerUp.Broadcast(PickupType);

			break;
		}
		default:
			break;
		}

		if (ActivePickup == EPickupType::Immortal || ActivePickup == EPickupType::MobilityUp)
			GetWorldTimerManager().SetTimer
			(
				PowerUpTimerHandle,
				this,
				&APlayerCharacter::TurnOffPowerUp,
				15.f,
				false
			);
	}
	else 
	{ SpawnComp->SaveSpawnPoint(*OtherActor); }
}

void APlayerCharacter::OnDamageTaken(float Value, FVector ObstacleLocation)
{
	if (!bCanTakeDamage) return;

	bCanTakeDamage = false;
	StatsComp->ReduceHealth(Value);

	GetWorldTimerManager().SetTimer
	(
		DamageCooldownHandle,
		this,
		&APlayerCharacter::ResetCanTakeDamage,
		1.f,
		false
	);

	GetWorldTimerManager().SetTimer
	(
		BlinkingHandle,
		this,
		&APlayerCharacter::StartBlink,
		0.2f,
		true,
		0.f
	);

	ApplyKnockbacK(ObstacleLocation);
}

void APlayerCharacter::ApplyKnockbacK(FVector& ObstacleLocation)
{
	MovementComp->Velocity = FVector::ZeroVector;

	FVector CurrentLocation = GetActorLocation();
	FVector Direction = (CurrentLocation - ObstacleLocation).GetSafeNormal();

	FVector Launch = Direction * KnockbackStrength;
	Launch.Z += KnockbackHeight;

	LaunchCharacter(Launch, true, true);

	if(PlayerController)
		PlayerController->SetIgnoreMoveInput(true);
}

void APlayerCharacter::ResetCanTakeDamage() { 
	bCanTakeDamage = true; 
	PlayerController->SetIgnoreMoveInput(false);
	GetWorldTimerManager().ClearTimer(BlinkingHandle);
}

void APlayerCharacter::TurnOffPowerUp() 
{ 
	if (ActivePickup == EPickupType::MobilityUp)
	{
		StatsComp->ResetEmpoweredStats();
		OnMobilityChange.Broadcast();
	}

	OnPowerupEnd.Broadcast();

	bCanPickupPowerUp = true;
	ActivePickup = EPickupType::None;
}

void APlayerCharacter::StartBlink()
{ 
	for (int32 Index = 0; Index < MeshComp->GetNumMaterials(); Index++)
		MeshComp->SetMaterial(Index, BlinkMaterial);

	GetWorldTimerManager().SetTimer
	(
		SingleBlinkHandle,
		this,
		&APlayerCharacter::RestoreMaterials,
		0.1f,
		false
	);
}

void APlayerCharacter::RestoreMaterials()
{
	for (int32 Index = 0; Index < MeshComp->GetNumMaterials(); Index++)
		if (OriginalMaterials[Index])
			MeshComp->SetMaterial(Index, OriginalMaterials[Index]);
}