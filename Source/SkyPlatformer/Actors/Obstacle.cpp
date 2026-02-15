#include "Obstacle.h"

AObstacle::AObstacle()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneComp = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(SceneComp);

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	MeshComp->SetupAttachment(SceneComp);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AObstacle::BeginPlay()
{
	Super::BeginPlay();

	OriginalLocation = GetActorLocation();

	if(TargetLocation.IsZero())
		TargetLocation = OriginalLocation;

	OriginalRotation = GetActorRotation();

	if(TargetRotation.IsZero())
		TargetRotation = OriginalRotation;
}

void AObstacle::MoveObstacle(float DeltaTime)
{
	FVector CurrentLocation = GetActorLocation();

	FVector NewLocation = FMath::VInterpConstantTo(CurrentLocation, TargetLocation, DeltaTime, MoveSpeed);

	SetActorLocation(NewLocation);
}

void AObstacle::RotateObstacle(float DeltaTime)
{
	if (bEndlessRotate)
	{
		if (Axis == ERotateByAxis::None) return;

		const float DegPerSec = RotateSpeed * DeltaTime;

		switch (Axis)
		{
		default:
			break;

		case ERotateByAxis::X:
			AddActorLocalRotation(FRotator
				(
					DegPerSec,
					0.f,
					0.f
				)
			);
			break;

		case ERotateByAxis::Y:
			AddActorLocalRotation(FRotator
				(
					0.f,
					0.f,
					DegPerSec
				)
			);
			break;

		case ERotateByAxis::Z:
			AddActorLocalRotation(FRotator
				(
					0.f,
					DegPerSec,
					0.f
				)
			);
			break;
		}

		return;
	}

	FRotator CurrentRotation = GetActorRotation();

	FRotator NewRotation = FMath::RInterpConstantTo
	(
		CurrentRotation,
		TargetRotation, 
		DeltaTime, 
		RotateSpeed
	);

	SetActorRotation(NewRotation);
}

void AObstacle::SwapLocationVectors()
{
	FVector TempVector = OriginalLocation;
	OriginalLocation = TargetLocation;
	TargetLocation = TempVector;
}

void AObstacle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
