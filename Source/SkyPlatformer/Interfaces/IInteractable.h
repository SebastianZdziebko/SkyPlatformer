#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"

#include "SkyPlatformer/Enums/EPickupType.h"

#include "IInteractable.generated.h"

UINTERFACE(MinimalAPI)
class UIInteractable : public UInterface
{
	GENERATED_BODY()
};

class SKYPLATFORMER_API IIInteractable
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintNativeEvent)
	EPickupType Interact();
};