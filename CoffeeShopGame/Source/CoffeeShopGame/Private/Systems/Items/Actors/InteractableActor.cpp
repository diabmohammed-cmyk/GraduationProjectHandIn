#include "Systems/Items/Actors/InteractableActor.h"
#include "Systems/Interaction System/Components/HighlightComponent.h"
#include "Systems/Interaction System/Components/PromptComponent/ItemPromptComponent.h"


//Setup
AInteractableActor::AInteractableActor()
{
	//Tick
	PrimaryActorTick.bCanEverTick = false;
	
	//Setup Components
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	HighlightComponent = CreateDefaultSubobject<UHighlightComponent>(TEXT("HighlightComponent"));
	ItemPromptComp = CreateDefaultSubobject<UItemPromptComponent>(TEXT("PromptComponent"));
	
	//Attach Components
	SetRootComponent(MeshComp);
	ItemPromptComp->SetupAttachment(MeshComp);

	//Replication
	MeshComp->SetIsReplicated(true);
}


//Visuals
void AInteractableActor::Local_StartHover_Implementation(FPlayerContext Context)
{
	IInteractable::Local_StartHover_Implementation(Context);

	if (HighlightComponent) HighlightComponent->EnableHighlight();
}

void AInteractableActor::Local_EndHover_Implementation(FPlayerContext Context)
{
	IInteractable::Local_EndHover_Implementation(Context);

	if (HighlightComponent) HighlightComponent->DisableHighlight();
}