#pragma once

#include "CoreMinimal.h"
#include "Systems/MachineSystem/MachinePart.h"
#include "ButtonMachinePart.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FButtonPressed);

UCLASS()
class COFFEESHOPGAME_API AButtonMachinePart : public AMachinePart
{
	GENERATED_BODY()

public:
	AButtonMachinePart();
	
	UPROPERTY(BlueprintAssignable)
	FButtonPressed OnButtonPressed;

protected:
	virtual void Local_StartHover_Implementation(FPlayerContext Context) override;
	virtual void Local_EndHover_Implementation(FPlayerContext Context) override;
	virtual bool Server_StartInteraction_Implementation(EActionId ActionId, FPlayerContext Context) override;
};
