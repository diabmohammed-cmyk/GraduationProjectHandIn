#include "Systems/ResourceConversionSystem/Components/ContainableComponent.h"
#include "NiagaraComponent.h"
#include "Characters/Components/StatHandlerCompatibleCharacterMovementComponent.h"
#include "Core/Framework/Subsystems/LookTraceSubsystem.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Actor.h"
#include "Components/SceneComponent.h"
#include "Systems/Items/Actors/ContainerItem.h"
#include "Systems/ResourceConversionSystem/Enums/ResourceType.h"
#include "Systems/ResourceConversionSystem/Objects/ContainerObject.h"
#include "Systems/ResourceConversionSystem/Structs/ResourceAmount.h"
#include "Systems/ResourceConversionSystem/Subsystems/ResourceConverterSubsystem.h"
#include "Systems/StatModificationSystem/GameTags.h"

#if WITH_EDITOR
#include "Kismet2/BlueprintEditorUtils.h"
#include "Engine/Blueprint.h"
#include "Engine/SimpleConstructionScript.h"
#include "Engine/SCS_Node.h"
#include "Engine/Blueprint.h"
#include "TimerManager.h"
#endif

class UResourceConverterSubsystem;



//GENERAL ---------------------------------------------------------------------------------------------------------------------------------------------------------
//Setup
UContainableComponent::UContainableComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	
	//Replication
	SetIsReplicatedByDefault(true);
	bReplicateUsingRegisteredSubObjectList = true;
}

// custom editor --> note: i dont understand this custom editor shit AT ALL since it's vibe coded (todo: understand how the fuck it works)
#if WITH_EDITOR

static UBlueprint* GetOwningBlueprint(UActorComponent* Component)
{
    if (!Component) return nullptr;
    AActor* Owner = Component->GetOwner();
    if (!Owner) return nullptr;
    UClass* Class = Owner->GetClass();
    if (!Class) return nullptr;
    return Cast<UBlueprint>(Class->ClassGeneratedBy);
}

static bool IsBlueprintSafeToModify(UBlueprint* Blueprint)
{
    if (!Blueprint) return false;
    if (!Blueprint->SimpleConstructionScript) return false;
    if (Blueprint->bBeingCompiled) return false;
    return true;
}

static bool NodeExistsInHierarchy(UBlueprint* Blueprint, const FString& BaseName, FName& OutName)
{
    UBlueprint* Current = Blueprint;
    while (Current)
    {
        if (Current->SimpleConstructionScript)
        {
            for (USCS_Node* Node : Current->SimpleConstructionScript->GetAllNodes())
            {
                if (!Node) continue;
                const FString Name = Node->GetVariableName().ToString();
                if (Name == BaseName || Name.StartsWith(BaseName + TEXT("_")))
                {
                    OutName = Node->GetVariableName();
                    return true;
                }
            }
        }
        Current = Cast<UBlueprint>(Current->ParentClass ? Current->ParentClass->ClassGeneratedBy : nullptr);
    }
    return false;
}

void UContainableComponent::OnComponentCreated()
{
    Super::OnComponentCreated();
    EnsurePourAnchorExists();
    EnsurePourNiagaraExists();
}

void UContainableComponent::PostEditUndo()
{
    Super::PostEditUndo();
    EnsurePourAnchorExists();
}

void UContainableComponent::EnsurePourAnchorExists()
{
    if (bIsEnsuringPourAnchor) return;
    UBlueprint* Blueprint = GetOwningBlueprint(this);
    if (!IsBlueprintSafeToModify(Blueprint)) return;

    bIsEnsuringPourAnchor = true;

    if (NodeExistsInHierarchy(Blueprint, TEXT("PourAnchor"), PourAnchorName))
    {
        bIsEnsuringPourAnchor = false;
        return;
    }

    USCS_Node* NewNode = Blueprint->SimpleConstructionScript->CreateNode(USceneComponent::StaticClass(), TEXT("PourAnchor"));
    if (!NewNode) { bIsEnsuringPourAnchor = false; return; }

    PourAnchorName = NewNode->GetVariableName();
    if (USCS_Node* RootNode = Blueprint->SimpleConstructionScript->GetDefaultSceneRootNode())
        RootNode->AddChildNode(NewNode);
    else
        Blueprint->SimpleConstructionScript->AddNode(NewNode);

    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);
    bIsEnsuringPourAnchor = false;
}

void UContainableComponent::EnsurePourNiagaraExists()
{
    if (bIsEnsuringPourNiagara) return;
    UBlueprint* Blueprint = GetOwningBlueprint(this);
    if (!IsBlueprintSafeToModify(Blueprint)) return;

    bIsEnsuringPourNiagara = true;

    if (NodeExistsInHierarchy(Blueprint, TEXT("PourVFX"), PourNiagaraName))
    {
        bIsEnsuringPourNiagara = false;
        return;
    }

    USCS_Node* NewNode = Blueprint->SimpleConstructionScript->CreateNode(UNiagaraComponent::StaticClass(), TEXT("PourVFX"));
    if (!NewNode) { bIsEnsuringPourNiagara = false; return; }

    PourNiagaraName = NewNode->GetVariableName();
    if (USCS_Node* RootNode = Blueprint->SimpleConstructionScript->GetDefaultSceneRootNode())
        RootNode->AddChildNode(NewNode);
    else
        Blueprint->SimpleConstructionScript->AddNode(NewNode);

    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);
    bIsEnsuringPourNiagara = false;
}
#endif

// begin play
void UContainableComponent::BeginPlay()
{
	Super::BeginPlay();

	
	//Get Owner + Mesh
	if (!Owner) Owner = GetOwner();
	if (!Owner) return;
	
	MeshComp = Owner->GetComponentByClass<UStaticMeshComponent>();
	

	//Get/Create Components
	TArray<USceneComponent*> Comps;
	Owner->GetComponents(Comps);
	for (USceneComponent* Comp : Comps)
	{
		// get PourAnchor
		if (Comp && Comp->GetName() == PourAnchorName)
		{
			PourAnchor = Comp;
		}
		// get Niagara Comp
		if (Comp && Comp->GetName() == PourNiagaraName)
		{
			NiagaraComponent = Cast<UNiagaraComponent>(Comp);
		}
	}
	
	if (!NiagaraComponent) NiagaraComponent = Owner->GetComponentByClass<UNiagaraComponent>();


	//Subsystems
	// LookTraceSubsystem
	LookTraceSubsystem = GetWorld()->GetSubsystem<ULookTraceSubsystem>();

	// RecipeSubsystem
	ResourceConverterSubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UResourceConverterSubsystem>();

	
	//Delegates Subscribing
	OnStartPour.AddDynamic(this, &UContainableComponent::StartPourVisuals);
	OnEndPour.AddDynamic(this, &UContainableComponent::EndPourVisuals);
	OnContainerEmpty.AddDynamic(this, &UContainableComponent::EmptiedDuringPourVisuals);
	if (bShouldDetectContentType) OnContainerFull.AddDynamic(this, &UContainableComponent::DetectContentType);

	
	//Default Variables
	SetupVariables();
	SetupForReplicatedObjects();
	SetupContainerObject();
}

void UContainableComponent::SetupVariables()
{
	CurrentPourRate = BasePourRate;

	TrySetupVariablesWithContainerData();
}

bool UContainableComponent::TrySetupVariablesWithContainerData()
{
	if (!ContainerData) return false;

	//Container
	AcceptedResourceTypes = ContainerData->AcceptedResourceTypes;
	DecayVolumeRate = ContainerData->DecayVolumeOverTimeRate;

	//Pouring
	HeldPouringHeight = ContainerData->HeightOverTargetUponPouringInto;
	BasePouringResource = ContainerData->PouringResource;
	PourDownTraceLength = ContainerData->PourDownTraceLength;
	PourDownTraceRadius = ContainerData->PourDownTraceRadius;
	PourDownTraceChannel = ContainerData->PourDownTraceChannel;

	//Volume
	MaxVolume = ContainerData->MaxVolume;
	
	return true;
}

void UContainableComponent::SetupContainerObject()
{
	if (!ContainerObject) return;
	ContainerObject->SetupData(bAcceptsAllResources, AcceptedResourceTypes, MaxVolume, StarterContents);
}


//Tick
void UContainableComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!Owner || !Owner->HasAuthority()) return;
	if (DecayVolumeRate > 0) RemoveVolumeSequentially(DeltaTime * DecayVolumeRate);
}



//INTERACTION ---------------------------------------------------------------------------------------------------------------------------------------------------------
//Pour Interaction
bool UContainableComponent::Server_StartInteraction_Implementation(EActionId ActionId, FPlayerContext PlayerContext)
{
	if (ActionId != EActionId::LeftMouseButton) return false;
		
	return StartHeldPourInteraction(PlayerContext.Interactor, PlayerContext.HolderComponent,
		PlayerContext.Interactor->GetStatHandleableCharMoveComp(), PlayerContext.LookedAtActor);
}

bool UContainableComponent::Server_TickInteraction_Implementation(EActionId ActionId, FPlayerContext PlayerContext, float DeltaTime)
{
	if (ActionId != EActionId::LeftMouseButton) return false;

	return TickHeldPourInteraction(PlayerContext.HolderComponent, PlayerContext.StatHandlerComponent, DeltaTime);
}

bool UContainableComponent::Server_EndInteraction_Implementation(EActionId ActionId, FPlayerContext PlayerContext)
{
	if (ActionId != EActionId::LeftMouseButton) return false;
	
	return EndHeldPourInteraction(PlayerContext.HolderComponent, PlayerContext.Interactor->GetStatHandleableCharMoveComp());
}

bool UContainableComponent::StartHeldPourInteraction(AActor* Interactor, UHolderComponent* HolderComp, UStatHandlerCompatibleCharacterMovementComponent* MovementComponent,
	AActor* PourTarget)
{
	if (!bCanPour) return false;
	if (!HolderComp) return false;
	if (!HolderComp->IsHoldingActor(Owner)) return false;

	if (MovementComponent && PourTarget) MovementComponent->BlockMovementAndJumpInput(true);
	
	TryMovePourerToTargetOrAnchor(HolderComp, Owner, PourTarget);
	
	OnStartPour.Broadcast(Interactor);
	
	return true;
}

bool UContainableComponent::TickHeldPourInteraction(UHolderComponent* HolderComp, UStatHandlerComponent* StatHandler, float DeltaTime)
{
	if (!HolderComp) return false;
	if (!HolderComp->IsHoldingActor(Owner)) return false;
	
	float PlayerPourRateMultiplier = 1;
	if (StatHandler) StatHandler->TryGetModifiedPropertyStat(TAG_PropertyStat_Player_PourRate, PlayerPourRateMultiplier);
	CurrentPourRate = BasePourRate * PlayerPourRateMultiplier;
	
	PourIntoTarget(PourTargetAsMovedOverObjectCached, DeltaTime);
	
	return true;
}

bool UContainableComponent::EndHeldPourInteraction(UHolderComponent* HolderComp, UStatHandlerCompatibleCharacterMovementComponent* MovementComponent)
{
	if (!HolderComp) return false;
	if (!HolderComp->IsHoldingActor(Owner)) return false;
	
	OnEndPour.Broadcast();

	ReturnPourerToHand(HolderComp);
	
	if (MovementComponent) MovementComponent->BlockMovementAndJumpInput(false);
	
	return true;
}


//Visuals
void UContainableComponent::StartPourVisuals_Implementation(AActor* PourInteractor)
{
	if (MeshComp)
	{
		InitialRotation = MeshComp->GetRelativeRotation();

		FVector LookAtPourInteractorDirection = (PourInteractor->GetActorLocation() - MeshComp->GetComponentLocation());
		FRotator LookAtPourInteractorRotation = LookAtPourInteractorDirection.Rotation();
		
		MeshComp->SetWorldRotation(FRotator(0, LookAtPourInteractorRotation.Yaw + 90.0f, 180.0f));
	}
	
	if (GetCurrentTotalVolume() <= 0.0f) return;

	if (NiagaraComponent) NiagaraComponent->Activate();
}

void UContainableComponent::EndPourVisuals_Implementation()
{
	if (NiagaraComponent) NiagaraComponent->Deactivate();
	
	if (MeshComp) MeshComp->SetRelativeRotation(InitialRotation);
}

void UContainableComponent::EmptiedDuringPourVisuals_Implementation()
{
	if (NiagaraComponent) NiagaraComponent->Deactivate();
}



//UTILITIES ---------------------------------------------------------------------------------------------------------------------------------------------------------
//Pouring
void UContainableComponent::TryMovePourerToTargetOrAnchor(UHolderComponent* HolderComp, AActor* Pourer, AActor* PourTarget)
{
	//Null Checks and such
	if (!HolderComp) return;
	if (!Pourer) return;
	if (!PourTarget) return;

	UContainableComponent* TargetContainable = PourTarget->GetComponentByClass<UContainableComponent>();
	if (!TargetContainable) return;


	//Move Pourer
	// detatch
	HolderComp->DetachItemStillAsHeld();

	
	// set location
	USceneComponent* PourTargetAnchor = TargetContainable->GetPourAnchor();
	if (PourTargetAnchor)
	{
		Pourer->SetActorLocation(PourTargetAnchor->GetComponentLocation() + FVector::UpVector * HeldPouringHeight);
	}
	else
	{
		MovePourerToTarget(Pourer, PourTarget);
	}


	//Cache Pour Target
	PourTargetAsMovedOverObjectCached = PourTarget;
}
void UContainableComponent::MovePourerToTarget(AActor* Pourer, AActor* PourTarget)
{
	FVector PourTargetLocation = PourTarget->GetActorLocation();

	FVector Origin, Extent;
	PourTarget->GetActorBounds(true, Origin, Extent);
	float HighestZ = Origin.Z + Extent.Z;
	
	FVector TopSurfaceOfTargetActor = FVector(PourTargetLocation.X, PourTargetLocation.Y, HighestZ);
	FVector PourLocation = TopSurfaceOfTargetActor + FVector::UpVector * HeldPouringHeight;
	
	Pourer->SetActorLocation(PourLocation);
}

void UContainableComponent::ReturnPourerToHand(UHolderComponent* HolderComp)
{
	if (HolderComp) HolderComp->ReattachItemStillAsHeld();
	
	PourTargetAsMovedOverObjectCached = nullptr;
}

void UContainableComponent::PourDownFromActor(AActor* InActor, float DeltaTime)
{
	if (!LookTraceSubsystem) return;
	if (!InActor) return;
	if (!bCanPour) return;
	
	FHitResult Hit = LookTraceSubsystem->GetHitResultFromTargetSphereTrace(InActor, FVector::DownVector,
		PourDownTraceLength, PourDownTraceRadius, PourDownTraceChannel);

	PourIntoTarget(Hit.GetActor(), DeltaTime);
}

void UContainableComponent::PourIntoTarget(AActor* PourTarget, float DeltaTime)
{
	//Return Check
	if (!bCanPour) return;
	
	
	//Get Pour Resource + Remove Poured Volume
	// setup
	EResourceType ResourceTypeToPour = EResourceType::DubiousResource;
	TArray<FResourceAmount> RemovedResources;
	const bool bConversion = (PourResourceSettings == EPourResourceSettings::GrindingConversion || PourResourceSettings == EPourResourceSettings::CoffeeMachineConversion);
	
	// get resource type to pour --> before removing
	if (!bConversion) ResourceTypeToPour = GetPouringResourceType(RemovedResources);
	
	// get volume amount
	float PouredVolume = DeltaTime * CurrentPourRate;
	float VolumeLeft = GetCurrentTotalVolume();
	
	float ClampedPouredVolume = FMath::Clamp(PouredVolume, 0.0f, VolumeLeft);
	RemovedResources = RemoveVolumeSequentially(ClampedPouredVolume);
	if (ClampedPouredVolume <= 0) return;
	
	// get resource type to pour --> after removing
	if (bConversion) ResourceTypeToPour = GetPouringResourceType(RemovedResources);


	//Pour Volume Amount
	// pour failed broadcast lambda
	auto PourFailed = [&](){ OnAddVolume.Broadcast(false, ClampedPouredVolume); };

	// if no viable target
	if (!PourTarget) {PourFailed(); return;}
	if (PourTargetCached != PourTarget)
	{
		PourTargetCached = PourTarget;
		PourTargetContainerCached = PourTargetCached->GetComponentByClass<UContainableComponent>();
	}
	if (!PourTargetContainerCached || !PourTargetContainerCached->bCanBePouredInto) {PourFailed(); return;}
	
	// if viable target
	float ExcessAmount = 0.0f;
	PourTargetContainerCached->TryAddVolume(ResourceTypeToPour, ClampedPouredVolume, ExcessAmount, false);
}

EResourceType UContainableComponent::GetPouringResourceType(TArray<FResourceAmount> RemovedResources)
{
	if (RemovedResources.Num() > 1) return EResourceType::DubiousResource;
	
	EResourceType RemovedResource = EResourceType::DubiousResource;
	if (!RemovedResources.IsEmpty()) RemovedResource = RemovedResources[0].ResourceType;
	
	switch (PourResourceSettings)
	{
		case EPourResourceSettings::BasePouringResource: return BasePouringResource;
		
		case EPourResourceSettings::RawContents: return GetHighestVolumeResource();
		
		case EPourResourceSettings::GrindingConversion:
		if (!ResourceConverterSubsystem) break;
		return ResourceConverterSubsystem->TryGetGrindConversionOutputResource(RemovedResource);
		
		case EPourResourceSettings::CoffeeMachineConversion:
		if (!ResourceConverterSubsystem) break;
		return ResourceConverterSubsystem->TryGetCoffeeMachineConversionOutputResource(RemovedResource);
	}
	
	return EResourceType::DubiousResource;
}

EResourceType UContainableComponent::GetHighestVolumeResource()
{
	//get resource of which there is most of and return it
	
	float HighestResourceAmount = 0;
	EResourceType HighestResourceType = BasePouringResource;
		
	for (auto ResourceAmount : GetCurrentVolumeMap())
	{		
		if (ResourceAmount.Amount > HighestResourceAmount)
		{
			HighestResourceAmount = ResourceAmount.Amount;
			HighestResourceType = ResourceAmount.ResourceType;
		}
	}
		
	return HighestResourceType;
}

USceneComponent* UContainableComponent::GetPourAnchor() const
{
	return PourAnchor;
}

//Conversion
void UContainableComponent::DetectContentType()
{
	if (!ResourceConverterSubsystem) return;
	
	TArray<FResourceAmount> ConvertedContent = GetCurrentVolumeMap();
	CurrentContentType = ResourceConverterSubsystem->FindContentTypeFromRecipe(ConvertedContent);
}

EContentType UContainableComponent::GetCurrentContentType()
{
	return CurrentContentType;
}

bool UContainableComponent::TryMixContents()
{	
	TArray<FResourceAmount> ConvertedContent = GetCurrentVolumeMap();
	if (!ResourceConverterSubsystem->TryConvertFromRecipe(ConvertedContent)) return false;
	
	SetCurrentVolumeMap(ConvertedContent);
	return true;
}

void UContainableComponent::TryGrindContents()
{
	for (int i = 0; i < GetCurrentVolumeMap().Num(); ++i)
	{
		EResourceType PreConversionResource = GetCurrentVolumeMap()[i].ResourceType;
		EResourceType PostConversionResource = ResourceConverterSubsystem->TryGetGrindConversionOutputResource(PreConversionResource);
		if (PostConversionResource == EResourceType::None) continue;

		float AmountRemoved = EmptySpecificVolumeFromIndex(i);
		float ExcessAmount = 0.0f;
		TryAddVolume(PostConversionResource, AmountRemoved, ExcessAmount, false);
	}
}


//Volume
// add / remove
bool UContainableComponent::TryAddVolume(EResourceType ResourceTypeToAdd, float Value, float& ExcessAmount, bool IgnoreAcceptedResourceTypes)
{
	if (!Owner || !Owner->HasAuthority()) return false;
	
	bool ResultStatus = ContainerObject->TryAddVolume(ResourceTypeToAdd, Value, ExcessAmount, IgnoreAcceptedResourceTypes);
    
	if (!ResultStatus) OnAddVolume.Broadcast(false, Value);
	else OnAddVolume.Broadcast(true, Value);

	if (bEmptyContainerBroadcasted)
	{
		OnContainerNotEmpty.Broadcast();
		bEmptyContainerBroadcasted = false;
	}
	
	if (IsFull() && !bFullContainerBroadcasted)
	{
		OnContainerFull.Broadcast();
		bFullContainerBroadcasted = true;
	}
    
	return ResultStatus;
}

TArray<FResourceAmount> UContainableComponent::RemoveVolumeSequentially(float Value)
{
	if (!Owner || !Owner->HasAuthority()) return TArray<FResourceAmount>();
	
	TArray<FResourceAmount> RemovedResources = ContainerObject->RemoveVolumeSequentially(Value);
	
	if (GetCurrentTotalVolume() <= 0.0f && !bEmptyContainerBroadcasted)
	{
		OnContainerEmpty.Broadcast();
		bEmptyContainerBroadcasted = true;
	}
	
	if (bFullContainerBroadcasted)
	{
		OnContainerNotFull.Broadcast();
		bFullContainerBroadcasted = false;
	}
	
	return RemovedResources;
}

// set / empty
void UContainableComponent::SetCurrentVolumeMap(TArray<FResourceAmount> InMap)
{
	if (!Owner || !Owner->HasAuthority()) return;
	
	ContainerObject->SetCurrentVolumeMap(InMap);
}

void UContainableComponent::EmptyVolume()
{
	if (!Owner || !Owner->HasAuthority()) return;
	
	ContainerObject->ZeroVolume();
}

float UContainableComponent::EmptySpecificVolume(EResourceType ResourceTypeToZero)
{
	if (!Owner || !Owner->HasAuthority()) return -1;
	
	return ContainerObject->ZeroSpecificVolume(ResourceTypeToZero);
}

float UContainableComponent::EmptySpecificVolumeFromIndex(int ResourceIndexToZero)
{
	if (!Owner || !Owner->HasAuthority()) return -1;
	
	return ContainerObject->ZeroSpecificVolumeFromIndex(ResourceIndexToZero);
}

// getters
UContainerObject* UContainableComponent::GetContainerObject()
{
	return ContainerObject;
}

bool UContainableComponent::IsFull()
{
	if (!IsValid(ContainerObject)) return 0.f;
	
	return ContainerObject->IsFull();
}

float UContainableComponent::GetMaxVolume()
{
	if (!IsValid(ContainerObject)) return 0.f;
	
	return ContainerObject->GetMaxVolume();
}

float UContainableComponent::GetCurrentTotalVolume()
{
	if (!IsValid(ContainerObject)) return 0.f;
	
	return ContainerObject->GetCurrentTotalVolume();
}

TArray<FResourceAmount> UContainableComponent::GetCurrentVolumeMap()
{
	if (!IsValid(ContainerObject)) return TArray<FResourceAmount>();
	
	return ContainerObject->GetCurrentVolumeMap();
}

float UContainableComponent::GetCurrentVolumeOfResource(EResourceType ResourceType)
{
	if (!IsValid(ContainerObject)) return 0.f;
	
	return ContainerObject->GetCurrentVolumeOfResource(ResourceType);
}

bool UContainableComponent::IsAvailableForAI() const
{
	return bAIAvailable;
}

void UContainableComponent::SetAvailableForAI(bool bIsAvailable)
{
	if (!Owner || !Owner->HasAuthority()) return;
	
	bAIAvailable = bIsAvailable;
}


//REPLICATION ---------------------------------------------------------------------------------------------------------------------------------------------------------
void UContainableComponent::SetupForReplicatedObjects()
{	
	if (!Owner|| !Owner->HasAuthority()) return;

	if (IsValid(ContainerObject))
	{
		RemoveReplicatedSubObject(ContainerObject);
		ContainerObject = nullptr;
	}

	ContainerObject = NewObject<UContainerObject>(this);
	AddReplicatedSubObject(ContainerObject);

	Owner->ForceNetUpdate();
}

void UContainableComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(UContainableComponent, ContainerObject);
	DOREPLIFETIME(UContainableComponent, CurrentContentType);
}