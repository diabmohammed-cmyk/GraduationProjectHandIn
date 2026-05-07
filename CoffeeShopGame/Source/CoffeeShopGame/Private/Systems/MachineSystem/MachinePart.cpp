#include "Systems/MachineSystem/MachinePart.h"
#include "Systems/Interaction System/Components/PromptComponent/ItemPromptComponent.h"


//Constructor
AMachinePart::AMachinePart()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	
	RootComponent = Root;
	MeshComp->SetupAttachment(Root);
	ItemPromptComp->SetupAttachment(Root);
}

bool AMachinePart::Init(AMachine* _Owner, FName _ParentSocket)
{
	if (!_Owner) return false;
	
	OwnerMachine = _Owner;
	ParentSocket = _ParentSocket;

	return true;
}