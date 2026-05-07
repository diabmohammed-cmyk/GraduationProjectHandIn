#pragma once

#include "CoreMinimal.h"
#include "Systems/Interaction System/Components/HighlightComponent.h"	
#include "BuildingHighlightComponent.generated.h"

UCLASS()
class COFFEESHOPGAME_API UBuildingHighlightComponent : public UHighlightComponent
{
	GENERATED_BODY()

public:
	virtual void Local_StartHover_Implementation(FPlayerContext Context) override;
	virtual void Local_EndHover_Implementation(FPlayerContext Context) override;
};