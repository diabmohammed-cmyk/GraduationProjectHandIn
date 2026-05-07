#pragma once

#include "CoreMinimal.h"
#include "Core/Data/Interfaces/Interactable.h"
#include "GameFramework/Actor.h"
#include "InteractableActor.generated.h"

class UItemPromptComponent;
class UHighlightComponent;

UCLASS()
class COFFEESHOPGAME_API AInteractableActor : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:
	AInteractableActor();

	//Methods --> Getters
	FName GetInteractableName() {return InteractableName;}
	FName GetInteractableDescription() {return InteractableDescription;}
	UStaticMeshComponent* GetMeshComponent() { return MeshComp; }

protected:
	//Variables
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FName InteractableName = "";
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FName InteractableDescription = "";
	
	//Variables --> Components
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* MeshComp = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UHighlightComponent* HighlightComponent = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UItemPromptComponent* ItemPromptComp = nullptr;

	//Methods --> Hover
	virtual void Local_StartHover_Implementation(FPlayerContext Context) override;
	virtual void Local_EndHover_Implementation(FPlayerContext Context) override;
};
