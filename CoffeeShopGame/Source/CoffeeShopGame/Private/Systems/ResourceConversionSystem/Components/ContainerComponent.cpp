#include "Systems/ResourceConversionSystem/Components/ContainerComponent.h"
#include "Core/Data/Interfaces/Fillable.h"
#include "Core/Framework/Subsystems/LookTraceSubsystem.h"
#include "Net/UnrealNetwork.h"
#include "Systems/ResourceConversionSystem/Objects/ContainerObject.h"


//todo: initializing data for containers needs to be reworked --> sloppily done rn
#pragma region Setup
UContainerComponent::UContainerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	//Replication
	SetIsReplicatedByDefault(true);
	bReplicateUsingRegisteredSubObjectList = true;
}

void UContainerComponent::BeginPlay()
{
	Super::BeginPlay();

	
	//Setting Components & Subsystems
	// LookTraceSubsystem
	LookTraceSubsystem = GetWorld()->GetSubsystem<ULookTraceSubsystem>();

	// RecipeSubsystem
	ResourceConverterSubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UResourceConverterSubsystem>();
	
	//Setting Up Stats --> so that owners without a data asset can still initialize through their own data
	TotalPourRate = StationaryPourRate;
	TryInitializeData();
}

bool UContainerComponent::SetupContainerData(UContainerData* ContainerData)
{
	if (!ContainerData) return false;
	
	//Container
	MaxVolume = ContainerData->MaxVolume;
	AcceptedResourceTypes = ContainerData->AcceptedResourceTypes;
	DecayVolumeOverTimeRate = ContainerData->DecayVolumeOverTimeRate;

	//Pouring
	HeightOverTargetUponPouringInto = ContainerData->HeightOverTargetUponPouringInto;
	PourDownTraceLength = ContainerData->PourDownTraceLength;
	PourDownTraceRadius = ContainerData->PourDownTraceRadius;
	PourDownTraceChannel = ContainerData->PourDownTraceChannel;
	DefaultPouringResourceType = ContainerData->PouringResource;

	//Recipe
	bConvertsResourcesToRecipe = ContainerData->bConvertsResourcesToRecipe;

	TryInitializeData();
	
	return true;
}

bool UContainerComponent::TryInitializeData()
{
	if (bHasInitializedData) return false;

	if (!GetOwner() || !GetOwner()->HasAuthority()) return false;

	InitializeData();
	
	return true;
}

void UContainerComponent::InitializeData()
{
	//Setup Replication for UObjects
	SetupForReplicatedObjects();
	
	if (IsValid(ContainerObject)) ContainerObject->SetupData(bAcceptsAllResources, AcceptedResourceTypes, MaxVolume, StarterContents);

	bHasInitializedData = true;
}
#pragma endregion



#pragma region Tick
void UContainerComponent::TickComponent(float DeltaTime, enum ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if (!GetOwner() || !GetOwner()->HasAuthority()) return;

	if (DecayVolumeOverTimeRate > 0) RemoveVolumeSequentially(DeltaTime * DecayVolumeOverTimeRate);
}
#pragma endregion



#pragma region Pouring
void UContainerComponent::PourIntoMovedOverTargetStart(UHolderComponent* HolderCompForPourer, AActor* PourTargetActor, float InPourRate)
{
	//Null Checks and Setting	
	if (!HolderCompForPourer) return;
	
	if (!PourTargetActor) return;

	AActor* MyPourer = GetOwner();
	if (!MyPourer) return;


	//Move Pourer
	// detatch
	HolderCompForPourer->DetachItemStillAsHeld();

	// set location
	FVector PourTargetLocation = PourTargetActor->GetActorLocation();

	FVector Origin, Extent;
	PourTargetActor->GetActorBounds(true, Origin, Extent);
	float HighestZ = Origin.Z + Extent.Z;
	
	FVector TopSurfaceOfTargetActor = FVector(PourTargetLocation.X, PourTargetLocation.Y, HighestZ);
	FVector PourLocation = TopSurfaceOfTargetActor + FVector::UpVector * HeightOverTargetUponPouringInto;
	
	MyPourer->SetActorLocation(PourLocation);


	//Set Pour Rate Multiplier
	SetTotalPourRate(InPourRate);


	PourTargetActorCached = PourTargetActor;
}

void UContainerComponent::PourIntoMovedOverTargetStartWithSpecificPourer(UHolderComponent* HolderCompForPourer,
	AActor* Pourer, AActor* PourTargetActor, float InPourRate)
{
	//Null Checks and Setting	
	if (!HolderCompForPourer) return;
	
	if (!PourTargetActor) return;

	AActor* MyPourer = Pourer;
	if (!MyPourer) return;


	//Move Pourer
	// detatch
	HolderCompForPourer->DetachItemStillAsHeld();

	// set location
	FVector PourTargetLocation = PourTargetActor->GetActorLocation();

	FVector Origin, Extent;
	PourTargetActor->GetActorBounds(true, Origin, Extent);
	float HighestZ = Origin.Z + Extent.Z;
	
	FVector TopSurfaceOfTargetActor = FVector(PourTargetLocation.X, PourTargetLocation.Y, HighestZ);
	FVector PourLocation = TopSurfaceOfTargetActor + FVector::UpVector * HeightOverTargetUponPouringInto;
	
	MyPourer->SetActorLocation(PourLocation);


	//Set Pour Rate Multiplier
	SetTotalPourRate(InPourRate);


	PourTargetActorCached = PourTargetActor;
}

void UContainerComponent::PourIntoMovedOverTargetEnd(UHolderComponent* HolderCompForPourer)
{
	if (HolderCompForPourer) HolderCompForPourer->ReattachItemStillAsHeld();

	if (PourTargetActorCached
		&&
		PourTargetActorCached->Implements<UFillable>())
	{
		IFillable::Execute_MixContents(PourTargetActorCached);
	}
	PourTargetActorCached = nullptr;
}

void UContainerComponent::SetTotalPourRate(float InPourRate)
{
	TotalPourRate = InPourRate;
}

void UContainerComponent::PourDownTick(float DeltaTime)
{
	if (!GetOwner()) return;
	if (!LookTraceSubsystem) return;
	
	FHitResult Hit = LookTraceSubsystem->GetHitResultFromTargetSphereTrace(GetOwner(), FVector::DownVector,
		PourDownTraceLength, PourDownTraceRadius, PourDownTraceChannel);

	PourIntoTargetTick(DeltaTime, Hit.GetActor());
}

void UContainerComponent::PourDownTickWithTracer(AActor* Tracer, float DeltaTime)
{
	if (!GetOwner()) return;
	if (!LookTraceSubsystem) return;
	
	FHitResult Hit = LookTraceSubsystem->GetHitResultFromTargetSphereTrace(Tracer, FVector::DownVector,
		PourDownTraceLength, PourDownTraceRadius, PourDownTraceChannel);

	PourIntoTargetTick(DeltaTime, Hit.GetActor());
}

void UContainerComponent::PourIntoTargetTick(float DeltaTime, AActor* PourTarget)
{	
	EResourceType ResourceTypeToPour = GetPouringResourceType();
	if (ResourceTypeToPour == EResourceType::None) return;
	
	
	//Pour Volume from Container + Save Value
	float PouredVolume = DeltaTime * TotalPourRate;
	float VolumeLeft = GetCurrentTotalVolume();
	
	
	float ClampedPouredVolume = FMath::Clamp(PouredVolume, 0.0f, VolumeLeft);
	
	RemoveVolumeSequentially(ClampedPouredVolume);

	if (ClampedPouredVolume <= 0) return;

	
	//Add Volume to...
	if (!PourTarget || !PourTarget->GetClass()->ImplementsInterface(UFillable::StaticClass()))
	{
		OnPourIntoEmptySpot.Broadcast(ClampedPouredVolume);
	}
	else
	{
		IFillable::Execute_PourInto(PourTarget, ResourceTypeToPour, ClampedPouredVolume);
	}
}
#pragma endregion



#pragma region Conversion Methods
bool UContainerComponent::TryMixContent()
{
	if (!bConvertsResourcesToRecipe) return false;
	
	TArray<FResourceAmount> ConvertedContent = GetCurrentVolumeMap();
	if (!ResourceConverterSubsystem->TryConvertFromRecipe(ConvertedContent)) return false;
	
	SetCurrentVolumeMap(ConvertedContent);
	return true;
}

void UContainerComponent::TryGrindContent()
{
	for (int i = 0; i < GetCurrentVolumeMap().Num(); ++i)
	{
		EResourceType PreConversionResource = GetCurrentVolumeMap()[i].ResourceType;
		EResourceType PostConversionResource = ResourceConverterSubsystem->TryGetGrindConversionOutputResource(PreConversionResource);
		if (PostConversionResource == EResourceType::None) continue;

		float AmountRemoved = ZeroSpecificVolumeFromIndex(i);
		float ExcessAmount = 0.0f;
		TryAddVolume(PostConversionResource, AmountRemoved, ExcessAmount, false, false);
	}
}
#pragma endregion



#pragma region Volume: Adders, Removers, Setters, etc.
// adders
bool UContainerComponent::TryAddVolume(EResourceType ResourceTypeToAdd, float Value, float& ExcessAmount, bool bPouringInto, bool IgnoreAcceptedResourceTypes)
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) return false;
	if (bPouringInto && !bCanBePouredInto)
	{
		OnAddVolume.Broadcast(false, Value); //false = it spilled out!
		return false;
	}
	
	bool ResultStatus = ContainerObject->TryAddVolume(ResourceTypeToAdd, Value, ExcessAmount, IgnoreAcceptedResourceTypes);
    
    if (bBroadCastEmptyContainer) //hmmm
    {
        OnContainerNonEmpty.Broadcast();
        bBroadCastEmptyContainer = false;
    }
    
    if (!ResultStatus) OnAddVolume.Broadcast(false, Value);
    else OnAddVolume.Broadcast(true, Value);
    
    return ResultStatus;
}

// removers
void UContainerComponent::RemoveVolumeSequentially(float Value)
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) return;
	
	ContainerObject->RemoveVolumeSequentially(Value);
	
	if (GetCurrentTotalVolume() <= 0.0f && !bBroadCastEmptyContainer)
	{
		OnContainerEmpty.Broadcast();
		bBroadCastEmptyContainer = true;
	}
}

//returns volume taken
TArray<FResourceAmount> UContainerComponent::TakeVolumeSequentially(float Value)
{
	return ContainerObject->TakeVolumeSequentially(Value);
}

void UContainerComponent::RemoveSpecificVolume(EResourceType ResourceTypeToRemove, float Value, float& ExcessAmount)
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) return;
	
	ContainerObject->RemoveSpecificVolume(ResourceTypeToRemove, Value, ExcessAmount);
	
	if (GetCurrentTotalVolume() <= 0.0f && !bBroadCastEmptyContainer)
	{
		OnContainerEmpty.Broadcast();
		bBroadCastEmptyContainer = true;
	}
}

void UContainerComponent::RemoveSpecificVolumeFromIndex(int ResourceIndexToRemoveFrom, float Value, float& ExcessAmount)
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) return;
		
	ContainerObject->RemoveSpecificVolumeFromIndex(ResourceIndexToRemoveFrom, Value, ExcessAmount);
	
	if (GetCurrentTotalVolume() <= 0.0f && !bBroadCastEmptyContainer)
	{
		OnContainerEmpty.Broadcast();
		bBroadCastEmptyContainer = true;
	}
}

// setters
void UContainerComponent::SetCurrentVolumeMap(TArray<FResourceAmount> InMap)
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) return;
	
	ContainerObject->SetCurrentVolumeMap(InMap);
}

void UContainerComponent::ZeroVolume()
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) return;
	
	ContainerObject->ZeroVolume();
}

float UContainerComponent::ZeroSpecificVolume(EResourceType ResourceTypeToZero)
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) return -1;
	
	return ContainerObject->ZeroSpecificVolume(ResourceTypeToZero);
}

float UContainerComponent::ZeroSpecificVolumeFromIndex(int ResourceIndexToZero)
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) return -1;
	
	return ContainerObject->ZeroSpecificVolumeFromIndex(ResourceIndexToZero);
}
#pragma endregion



#pragma region Getters
UContainerObject* UContainerComponent::GetContainerObject()
{
	return ContainerObject;
}

bool UContainerComponent::IsFull()
{
	if (!IsValid(ContainerObject)) return 0.f;
	
	return ContainerObject->IsFull();
}

float UContainerComponent::GetMaxVolume()
{
	if (!IsValid(ContainerObject)) return 0.f;
	
	return ContainerObject->GetMaxVolume();
}

float UContainerComponent::GetCurrentTotalVolume()
{
	if (!IsValid(ContainerObject)) return 0.f;
	
	return ContainerObject->GetCurrentTotalVolume();
}

TArray<FResourceAmount> UContainerComponent::GetCurrentVolumeMap()
{
	if (!IsValid(ContainerObject)) return TArray<FResourceAmount>();
	
	return ContainerObject->GetCurrentVolumeMap();
}

float UContainerComponent::GetCurrentVolumeOfResource(EResourceType ResourceType)
{
	if (!IsValid(ContainerObject)) return 0.f;
	
	return ContainerObject->GetCurrentVolumeOfResource(ResourceType);
}

EResourceType UContainerComponent::GetPouringResourceType()
{
	//if we dont convert content, return set pouring resource type
	if (!bConvertsResourcesToRecipe && bUseDefaultPouringResourceInsteadOfContents) return DefaultPouringResourceType;

	
	//if we DO convert content, get resource of which there is most of and return it
	float HighestResourceAmount = 0;
	EResourceType HighestResourceType = DefaultPouringResourceType;
		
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
#pragma endregion



#pragma region AI Methods
// function is here so that AI can see if the item is avalible for them
bool UContainerComponent::IsAvailableForAI(){
	if (IsFull() && !AIPickedUp)
	{
		return true;
	}
	
	return false;
}

// function for the AI so they can mark a container as picked up for them
void UContainerComponent::AIPickUp(bool pickedUp)
{
	AIPickedUp = pickedUp;
}
#pragma endregion



#pragma region Replication
void UContainerComponent::SetupForReplicatedObjects()
{
	//create replicated Container UObject on Server
	
	if (!GetOwner() || !GetOwner()->HasAuthority()) return;

	if (IsValid(ContainerObject))
	{
		RemoveReplicatedSubObject(ContainerObject);
		ContainerObject = nullptr;
	}

	ContainerObject = NewObject<UContainerObject>(this);
	AddReplicatedSubObject(ContainerObject);

	GetOwner()->ForceNetUpdate();
}

void UContainerComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UContainerComponent, ContainerObject);
}
#pragma endregion
