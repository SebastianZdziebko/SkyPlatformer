#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "SkyPlatformer/Enums/ERotateByAxis.h"

#include "Obstacle.generated.h"

UCLASS()
class SKYPLATFORMER_API AObstacle : public AActor
{
	GENERATED_BODY()

protected:
	/* */
	UPROPERTY(EditAnywhere)
	USceneComponent* SceneComp;

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* MeshComp;

	/* Properties used to move actor in world space */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Move Properties")
	bool bActiveMoving{ false };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Move Properties", meta = (EditCondition = "bActiveMoving"))
	FVector TargetLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Move Properties", meta = (EditCondition = "bActiveMoving"))
	float MoveSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Move Properties", meta = (EditCondition = "bActiveMoving"))
	bool bLoopMove{ false };

	/* Properties used to rotate actor */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rotate Properties")
	bool bActiveRotating{ false };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rotate Properties", meta = (EditCondition = "bActiveRotating"))
	FRotator TargetRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rotate Properties", meta = (EditCondition = "bActiveRotating"))
	float RotateSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rotate Properties", meta = (EditCondition = "bActiveRotating"))
	bool bEndlessRotate{ false };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rotate Properties", meta = (EditCondition = "bEndlessRotate"))
	TEnumAsByte<ERotateByAxis> Axis{ ERotateByAxis::None };

public:	
	AObstacle();

	/* Original properties of actor, including his location and rotation in world */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Original Properties")
	FVector OriginalLocation;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Original Properties")
	FRotator OriginalRotation;

protected:
	virtual void BeginPlay() override;

	/* Functions for managing obstacle in game world (moving, rotating and shaking) */
	UFUNCTION(BlueprintCallable)
	void MoveObstacle(float DeltaTime);

	UFUNCTION(BlueprintCallable)
	void RotateObstacle(float DeltaTime);

	/* Helper function to swap OriginalLocation vector with TargetLocation */
	UFUNCTION(BlueprintCallable)
	void SwapLocationVectors();

public:	
	virtual void Tick(float DeltaTime) override;
};