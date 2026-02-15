#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum EStat
{
	Speed UMETA(DisplayName = "Speed"),
	Health UMETA(DisplayName = "Health"),
	MaxHealth UMETA(DisplayName = "Max Health"),
	JumpStrength UMETA(DisplayName = "Jump Strength")
};