#include "SpawnComponent.h"

#include "Kismet/GameplayStatics.h"

#include "SkyPlatformer/Characters/PlayerCharacter.h"
#include "SkyPlatformer/Actors/SpawnPoint.h"

USpawnComponent::USpawnComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void USpawnComponent::BeginPlay()
{
	Super::BeginPlay();
	
	Owner = Cast<APlayerCharacter>(GetOwner());
}

void USpawnComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void USpawnComponent::SaveSpawnPoint(AActor& OverlappedActor) 
{ 
	ASpawnPoint* PotentialSpawnPoint = Cast<ASpawnPoint>(&OverlappedActor);

	if (!PotentialSpawnPoint) return;

	if (LastSpawnPoint == PotentialSpawnPoint) return;

	LastSpawnPoint = PotentialSpawnPoint;
}

void USpawnComponent::SpawnAfterFall() 
{ 
	if (!LastSpawnPoint) return;

	OnPlayerFall.Broadcast(25.f);
	UGameplayStatics::SetGamePaused(GetWorld(), false);

	Owner->SetActorLocationAndRotation
	(
		LastSpawnPoint->SpawnLocation,
		LastSpawnPoint->SpawnRotation
	);
}