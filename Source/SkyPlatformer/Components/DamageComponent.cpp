#include "DamageComponent.h"

#include "SkyPlatformer/Characters/PlayerCharacter.h"

UDamageComponent::UDamageComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UDamageComponent::BeginPlay()
{
	Super::BeginPlay();

	Owner = GetOwner();

	OwnerStaticMesh = Owner->GetComponentByClass<UStaticMeshComponent>();

	OwnerStaticMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	OwnerStaticMesh->SetCollisionResponseToAllChannels(ECR_Overlap);
	OwnerStaticMesh->SetGenerateOverlapEvents(true);

	OwnerStaticMesh->OnComponentBeginOverlap.AddDynamic(this, &UDamageComponent::DetectPlayer);
	OwnerStaticMesh->OnComponentEndOverlap.AddDynamic(this, &UDamageComponent::OnEndOverlap);
}

void UDamageComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UDamageComponent::DetectPlayer
(
	UPrimitiveComponent* OverlappedComponent, 
	AActor* OtherActor, 
	UPrimitiveComponent* OtherComp, 
	int32 OtherBodyIndex, 
	bool bFromSweep, 
	const FHitResult& SweepResult
)
{
	Player = Cast<APlayerCharacter>(OtherActor);

	if (!Player) return;

	FVector Location = GetOwner()->GetActorLocation();

	DealDamage.AddUniqueDynamic
	(
		Player,
		&APlayerCharacter::OnDamageTaken
	);

	/* Timer applies immediate damage and then ticks every 1s while overlapping  */
	GetWorld()->GetTimerManager().SetTimer
	(
		DamageTickHandle,
		this,
		&UDamageComponent::ApplyDamage,
		1.f,
		true,
		0.f
	);
}

void UDamageComponent::OnEndOverlap
(
	UPrimitiveComponent* OverlappedComponent, 
	AActor* OtherActor, 
	UPrimitiveComponent* OtherComp, 
	int32 OtherBodyIndex
)
{
	if (OtherActor != Player) return;

	GetWorld()->GetTimerManager().ClearTimer(DamageTickHandle);
	Player = nullptr;
}

void UDamageComponent::ApplyDamage()
{
	if (!Player) return;

	DealDamage.Broadcast
	(
		DamageValue,
		GetOwner()->GetActorLocation()
	);
}