#include "Systems/Building System/Components/BuildingHighlightComponent.h"
#include "Systems/Building System/Components/BuildingComponent.h"

void UBuildingHighlightComponent::Local_StartHover_Implementation(FPlayerContext Context)
{
	Context.BuildingComponent->SetHightlightComponent(this);
	if (!Context.BuildingComponent->IsInBuildMode())
		return;

	EnableHighlight();
}

void UBuildingHighlightComponent::Local_EndHover_Implementation(FPlayerContext Context)
{
	Context.BuildingComponent->SetHightlightComponent(nullptr);
	if (!Context.BuildingComponent->IsInBuildMode())
		return;

	DisableHighlight();
}
