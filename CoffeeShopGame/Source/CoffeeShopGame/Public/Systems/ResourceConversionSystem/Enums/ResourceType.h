#pragma once

#include "CoreMinimal.h"
#include "ResourceType.generated.h"

//TODO: Split up the enum into multiples for easier handling
//Ingredients should be in its own enum, drinks in their own etc.


UENUM(BlueprintType)
enum class EResourceType : uint8
{
	None					UMETA(Hidden),
	

	
	//BASE INGREDIENTS
	BaseIngredientsHeader	UMETA(DisplayName="=== BASE INGREDIENTS ============"),
	
	CoffeeBeans				UMETA(DisplayName="Beans   | CoffeeBeans"),
	SpiderBeans				UMETA(DisplayName="Beans   | SpiderBeans"),
	ArabicBeans				UMETA(DisplayName="Beans   | ArabicBeans"),
	CoffeePowder			UMETA(DisplayName="Powder | CoffeePowder"),
	SpiderPowder			UMETA(DisplayName="Powder | SpiderPowder"),
	ArabicPowder			UMETA(DisplayName="Powder | ArabicPowder"),
	
	Space1					UMETA(DisplayName="                                 "),

	
	//BASE DRINKS
	BaseDrinksHeader		UMETA(DisplayName="=== BASE DRINKS ================="),
	
	BasicCoffee				UMETA(DisplayName="BasicCoffee"),
	SpiderCoffee			UMETA(DisplayName="SpiderCoffee"),
	ArabicCoffee			UMETA(DisplayName="ArabicCoffee"),
	Milk					UMETA(DisplayName="Milk"),
	
	Space2					UMETA(DisplayName="                                 "),

	
	//DRINKS
	DrinksHeader			UMETA(DisplayName="=== DRINKS ======================="),
	
	BasicCoffeeWithMilk		UMETA(DisplayName="BasicCoffeeWithMilk"),
	SpiderCoffeeWithMilk	UMETA(DisplayName="SpiderCoffeeWithMilk"),
	ArabicCoffeeWithMilk	UMETA(DisplayName="ArabicCoffeeWithMilk"),
	Latte					UMETA(DisplayName="Latte"),
	
	Space3					UMETA(DisplayName="                                 "),

	
	//MISC
	MiscHeader				UMETA(DisplayName="=== MISC ========================="),
	
	Energy					UMETA(DisplayName="Energy"),
	DubiousResource			UMETA(DisplayName="DubiousResource")
};
