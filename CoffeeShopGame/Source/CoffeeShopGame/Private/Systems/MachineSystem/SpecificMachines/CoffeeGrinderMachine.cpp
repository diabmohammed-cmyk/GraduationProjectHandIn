#include "Systems/MachineSystem/SpecificMachines/CoffeeGrinderMachine.h"
#include "NiagaraComponent.h"
#include "Systems/MachineSystem/MachineParts/BaseWindingHandleMachinePart.h"
#include "Systems/MachineSystem/MachineParts/ContainerViaOwnerMachinePart.h"
#include "Systems/MachineSystem/MachineParts/HoldableContainerViaOwnerMachinePart.h"
#include "Systems/ResourceConversionSystem/Subsystems/ResourceConverterSubsystem.h"


//Setup
ACoffeeGrinderMachine::ACoffeeGrinderMachine()
{
	PrimaryActorTick.bCanEverTick = true;

	PourVfxComp = CreateDefaultSubobject<UNiagaraComponent>("PourVFXComp");
	PourVfxComp->SetupAttachment(MeshComp);
}

void ACoffeeGrinderMachine::BeginPlay()
{
	Super::BeginPlay();
	
	//Components
	for (auto MachinePart : InstancedMachineParts)
	{
		if (!MachinePart) continue;
		if (!IsValid(WindingHandle)) WindingHandle = Cast<ABaseWindingHandleMachinePart>(MachinePart);
		if (Cast<AContainerViaOwnerMachinePart>(MachinePart)) PreGrindedContainer = MachinePart->GetComponentByClass<UContainableComponent>();
		if (Cast<AHoldableContainerViaOwnerMachinePart>(MachinePart)) PostGrindedContainer = MachinePart->GetComponentByClass<UContainableComponent>();
	}
	
	//Subsystems
	ResourceConverterSubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UResourceConverterSubsystem>();
}


//Tick
void ACoffeeGrinderMachine::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	TickGrindProgress(DeltaTime);
}

void ACoffeeGrinderMachine::TickGrindProgress(float DeltaTime)
{	
	if (!PreGrindedContainer || !PostGrindedContainer) return;
	if (WindingHandle->GetRotationDelta() <= 0) return;
	
	ResourceConverterSubsystem->TryMoveContentAndGrind(GrindSpeed * WindingHandle->GetRotationDelta() * DeltaTime,
		PreGrindedContainer->GetContainerObject(), PostGrindedContainer->GetContainerObject());
}
