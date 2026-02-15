#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class EPickupType : uint8
{
	None		UMETA(DisplayName = "None"),
	Points		UMETA(DisplayName = "Points"),
	HealthUp	UMETA(DisplayName = "Health"),
	MobilityUp	UMETA(DisplayName = "Mobility Power Up"),
	Immortal	UMETA(DisplayName = "Immortality Power Up")
};