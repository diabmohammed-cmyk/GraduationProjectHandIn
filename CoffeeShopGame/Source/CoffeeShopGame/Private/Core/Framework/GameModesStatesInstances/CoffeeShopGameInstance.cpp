#include "Core/Framework/GameModesStatesInstances/CoffeeShopGameInstance.h"
#include "Systems/Interaction System/Components/PromptComponent/ActionPromptSubsystem.h"

void UCoffeeShopGameInstance::Init()
{
	Super::Init();

	RecipeSubsystem = GetSubsystem<UResourceConverterSubsystem>();
	RecipeSubsystem->InitSubsystem(AvailableRecipes, PreDiscoveredRecipes, AvailableGrindConversions, AvailableCoffeeMachineConversions);
	
	ActionPromptSubsystem = GetSubsystem<UActionPromptSubsystem>();
	ActionPromptSubsystem->InitSubsystem(ActionPromptsData, PromptWidgetBoxClass, PlayerPromptWidgetClass);
}
