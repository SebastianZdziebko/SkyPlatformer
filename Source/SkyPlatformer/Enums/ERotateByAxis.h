#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum ERotateByAxis
{
	None UMETA(DisplayName = "None"),
	X UMETA(DisplayName = "Rotate Around X"),
	Y UMETA(DisplayName = "Rotate Around Y"),
	Z UMETA(DisplayName = "Rotate Around Z")
};
