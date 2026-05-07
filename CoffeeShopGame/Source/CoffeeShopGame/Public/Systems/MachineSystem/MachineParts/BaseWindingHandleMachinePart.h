#pragma once

#include "CoreMinimal.h"
#include "Systems/MachineSystem/MachinePart.h"
#include "BaseWindingHandleMachinePart.generated.h"

UCLASS()
class COFFEESHOPGAME_API ABaseWindingHandleMachinePart : public AMachinePart
{
	GENERATED_BODY()

public:
	//Constructor & Overrides
	ABaseWindingHandleMachinePart();

	//Methods
	UFUNCTION(BlueprintCallable, BlueprintPure)
	float GetRotationDelta();
	
protected:
	//Variables --> Editable, Static Vars	
	UPROPERTY(EditAnywhere)
	float VisualHandleSpinRate = 2.0;
	
	UPROPERTY(EditAnywhere)
	float FromCenterDistance = 2.0;


	//Variables --> Hidden, Dynamic Vars
	// for rotating via camera	
	UPROPERTY()
	FPlane RotationPlane = FPlane();
	
	// for rotating via mouse pos
	UPROPERTY()
	APlayerController* PlayerController = nullptr;
	
	UPROPERTY()
	FVector2D InitialMousePosition;

	UPROPERTY()
	float LastAngle = 0;
	
	// for both
	UPROPERTY()
	float RotationDelta = 0;
	
	
	//Methods
	UFUNCTION()
	virtual float TickRotateHandleViaCamera(float DeltaTime);
	
	UFUNCTION()
	virtual float TickRotateHandleViaMousePos(float DeltaTime);
	
	
	//Interface
	virtual void Local_StartHover_Implementation(FPlayerContext Context) override;
	virtual void Local_EndHover_Implementation(FPlayerContext Context) override;
	virtual bool Server_StartInteraction_Implementation(EActionId ActionId, FPlayerContext Context) override;
	virtual bool Server_TickInteraction_Implementation(EActionId ActionId, FPlayerContext Context, float DeltaTime) override;
	virtual bool Server_EndInteraction_Implementation(EActionId ActionId, FPlayerContext Context) override;
	
		
	//Restore Input
	UFUNCTION(Client, Reliable)
	void Client_RestoreGameInput();
};
