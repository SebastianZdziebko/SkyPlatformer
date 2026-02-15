#include "ShakeComponent.h"

#include "SkyPlatformer/Actors/Obstacle.h"

UShakeComponent::UShakeComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	Owner = GetOwner();
}

void UShakeComponent::BeginPlay()
{
	Super::BeginPlay();

	ShakeManager = &GetWorld()->GetTimerManager();

	MeshComp = Owner->FindComponentByClass<UStaticMeshComponent>();
	CollisionComp = SearchComponentByName(TEXT("Collision"));

	OriginalRelativeLocation = MeshComp->GetRelativeLocation();
	OriginalRelativeRotation = MeshComp->GetRelativeRotation();
}

void UShakeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	/* Check player's collision with actor's mesh */
	if (!MeshComp->IsOverlappingActor(GetWorld()->GetFirstPlayerController()->GetPawn())) return;

	if (!bIsUnstable) return;

	if (ShakeCounter == 2 && !ShakeManager->IsTimerActive(ShakeHandle))
	{
		ShakeManager->SetTimer
		(
			ShakeHandle,
			this,
			&UShakeComponent::DropObstacle,
			1.f,
			false,
			1.0f
		);
	}
	else
		StartShaking();

	if (!ShakeManager->IsTimerActive(ResetTimer))
	{
		ShakeManager->SetTimer
		(
			ResetTimer,
			this,
			&UShakeComponent::ResetObstacle,
			10.f,
			false
		);
	}
}

void UShakeComponent::ShakeObstacle()
{
	/* Accumulates effect duration (accelerated x4) */
	ShakeElapsed += GetWorld()->GetDeltaSeconds() * 4;												

	/* Calculating phase based on frequency and accelerated time */
	float Phase = 2.f * PI * ShakeFrequency * ShakeElapsed;

	/* Calculating axes offsets and update mesh location */
	float OffsetX = (FMath::Sin(Phase) + FMath::Sin(Phase * 3.f)) * ShakeAmplitude;
	float OffsetY = (FMath::Cos(Phase) + FMath::Cos(Phase * 3.f)) * ShakeAmplitude * 0.5f;

	FVector NewLocation = OriginalRelativeLocation + FVector(OffsetX, OffsetY, 0.f);
	MeshComp->SetRelativeLocation(NewLocation);

	/* Rotating mesh based on previous calculated phase */
	float Rotate = FMath::Sin(Phase * 0.5f);

	FRotator ShakeRotation = OriginalRelativeRotation + FRotator(Rotate, 0.f, 0.f);
	MeshComp->SetRelativeRotation(ShakeRotation);

	/* Check how long object is shaking (2.f = 0.5 second) */
	if (ShakeElapsed >= 2.f)
	{
		/* Back mesh to original transform */
		MeshComp->SetRelativeLocation(OriginalRelativeLocation);
		MeshComp->SetRelativeRotation(OriginalRelativeRotation);

		/* Stop shake timer and reset effect duration */
		ShakeManager->ClearTimer(ShakeHandle);
		ShakeElapsed = 0.f;

		/* Counts number of shakes */
		ShakeCounter++;
	}
}

void UShakeComponent::StartShaking()
{
	if (!ShakeManager->IsTimerActive(ShakeHandle))

		ShakeManager->SetTimer
		(
			ShakeHandle,
			this,														
			&UShakeComponent::ShakeObstacle,											
			1.f / 60.f,																	
			true,																			
			1.0f																		
		);
}

void UShakeComponent::DropObstacle()
{
	Owner->SetRootComponent(MeshComp);														
	MeshComp->SetSimulatePhysics(true);															
	MeshComp->SetEnableGravity(true);															
	MeshComp->SetCollisionProfileName(TEXT("PhysicsActor"));									

	CollisionComp->AttachToComponent(MeshComp, FAttachmentTransformRules::KeepWorldTransform);		
	CollisionComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	MeshComp->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Ignore);
	MeshComp->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Ignore);
	MeshComp->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
}

void UShakeComponent::ResetObstacle()
{
	MeshComp->SetSimulatePhysics(false);
	MeshComp->SetEnableGravity(false);

	CollisionComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	MeshComp->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
	MeshComp->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	MeshComp->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);

	AObstacle* OwnerObstacle = Cast<AObstacle>(Owner);

	OwnerObstacle->SetActorLocation(OwnerObstacle->OriginalLocation);
	OwnerObstacle->SetActorRotation(OwnerObstacle->OriginalRotation);

	MeshComp->SetRelativeRotation(OriginalRelativeRotation);

	ShakeCounter = 0;
}

UPrimitiveComponent* UShakeComponent::SearchComponentByName(FName CompName)
{
	for (UActorComponent* PotentialComp : Owner->GetComponents())									
		if (PotentialComp && PotentialComp->GetName() == CompName)
			return Cast<UPrimitiveComponent>(PotentialComp);										

	return nullptr;
}