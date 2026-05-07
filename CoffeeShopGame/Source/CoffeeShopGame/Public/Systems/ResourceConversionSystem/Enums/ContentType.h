#pragma once

#include "CoreMinimal.h"
#include "ContentType.generated.h"

UENUM(BlueprintType)
enum class EContentType : uint8
{
	DubiousCoffee			UMETA(DisplayName="DubiousCoffee"),
	
	BasicCoffee				UMETA(DisplayName="BasicCoffee"),
	SpiderCoffee			UMETA(DisplayName="SpiderCoffee"),
	ArabicCoffee			UMETA(DisplayName="ArabicCoffee"),
	Milk					UMETA(DisplayName="Milk"),
	
	BasicCoffeeWithMilk		UMETA(DisplayName="BasicCoffeeWithMilk"),
	SpiderCoffeeWithMilk	UMETA(DisplayName="SpiderCoffeeWithMilk"),
	ArabicCoffeeWithMilk	UMETA(DisplayName="ArabicCoffeeWithMilk"),
	Latte					UMETA(DisplayName="Latte")
};