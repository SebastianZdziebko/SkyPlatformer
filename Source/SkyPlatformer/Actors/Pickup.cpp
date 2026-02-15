#include "Pickup.h"

APickup::APickup()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneComp = CreateDefaultSubobject<USceneComponent>(TEXT("Scene Comp"));
	SetRootComponent(SceneComp);

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Comp"));
	MeshComp->SetupAttachment(SceneComp);
}

void APickup::BeginPlay()
{
	Super::BeginPlay();

	OriginalLocation = GetActorLocation();

	TargetLocation = FVector
	(
		OriginalLocation.X,
		OriginalLocation.Y,
		OriginalLocation.Z + LevitateHeight
	);

	MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	MeshComp->SetCollisionResponseToAllChannels(ECR_Ignore);
	MeshComp->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	MeshComp->SetGenerateOverlapEvents(true);
}

void APickup::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	Levitate(DeltaTime);
}

void APickup::Levitate(float DeltaTime)
{
	/* Levitate in Z axis */
	FVector CurrentLocation = GetActorLocation();
	FVector NewLocation;

	if (CurrentLocation.Equals(OriginalLocation, 1.f) || LevitateUp)
	{
		NewLocation = FMath::VInterpConstantTo
		(
			CurrentLocation, 
			TargetLocation, 
			DeltaTime, 
			LevitateSpeed
		);

		LevitateUp = true;
	}
	
	if (CurrentLocation.Equals(TargetLocation, 1.f) || !LevitateUp) 
	{
		NewLocation = FMath::VInterpConstantTo
		(
			CurrentLocation,
			OriginalLocation,
			DeltaTime,
			LevitateSpeed
		);

		LevitateUp = false;
	}

	SetActorLocation(NewLocation);

	/* Rotate by Z axis */
	const float DegPerSec = RotateSpeed * DeltaTime;
	
	AddActorWorldRotation(
		FRotator
		(
			0.f,
			DegPerSec,
			0.f
		)
	);
}

EPickupType APickup::Interact_Implementation() 
{ 
	return Type; 
}