#include "Systems/Building System/Components/BuildableComponent.h"

#include "Systems/Building System/Components/BuildingComponent.h"
#include "Systems/Building System/Subsystems/BuildingSubsystem.h"
#include "Systems\Interaction System\Components\PromptComponent\PromptWidgetBox.h"
#include "Core/Data/DataAssets/ItemData.h"


void UBuildableComponent::BeginPlay()
{
	Super::BeginPlay();

	MeshComponent = Cast<UStaticMeshComponent>(GetOwner()->GetComponentByClass(UStaticMeshComponent::StaticClass()));
}

void UBuildableComponent::Local_StartHover_Implementation(FPlayerContext Context)
{
	if (!Context.BuildingComponent->IsInBuildMode())
		ItemPromptComp->GetPromptBox()->SetVisibility(ESlateVisibility::Hidden);
	else
		ItemPromptComp->GetPromptBox()->SetVisibility(ESlateVisibility::HitTestInvisible);

	Context.BuildingComponent->SetBuildableComponent(this);

	Super::Local_StartHover_Implementation(Context);
}

void UBuildableComponent::Local_EndHover_Implementation(FPlayerContext Context)
{
	Context.BuildingComponent->SetBuildableComponent(nullptr);

	Super::Local_EndHover_Implementation(Context);
}

bool UBuildableComponent::Local_StartInteraction_Implementation(EActionId ActionId, FPlayerContext Context)
{
	if (!Context.BuildingComponent->IsInBuildMode()) return false;
	if (ActionId != EActionId::E) return false;

	UBuildingComponent* BuildingComponent = Context.BuildingComponent;
	if (!BuildingComponent) return false;
	if (!BuildingComponent->IsInBuildMode())
		return false;

	UBuildingSubsystem* BuildingSubsystem = GetWorld()->GetSubsystem<UBuildingSubsystem>();

	if(!BuildingComponent->HavePreview())
	{
		ENetRole NetMode = GetOwnerRole();
		// Pre-update the grid on the clients for a more instant response
		if(!Freeform)
			if(NetMode != ENetRole::ROLE_Authority)
			BuildingSubsystem->SetTilesWithDataAsset(Context.LookedAtActor->GetActorLocation() - BuildingComponent->GetGridOrigin(), FurnitureData ? FurnitureData->Blocks : TArray<FIntVector2>{FIntVector2::ZeroValue}, true);

		if(FurnitureData)
			BuildingComponent->SetPreviewMesh(FurnitureData, Freeform);
		else
			BuildingComponent->SetPreviewMesh(MeshComponent->GetStaticMesh(), MeshComponent->GetComponentRotation(), MeshComponent->GetComponentScale(), Freeform);
	}
	else
	{
		if (!Freeform && !BuildingSubsystem->CanPlaceFurniture(Context.LookedAtLocation - BuildingComponent->GetGridOrigin(), FurnitureData ? FurnitureData->Blocks : TArray<FIntVector2>{ FIntVector2::ZeroValue }))
			return false;

		// Pre-update the grid for the clients for a more instant response
		if (!Freeform && GetOwnerRole() != ENetRole::ROLE_Authority)
			BuildingSubsystem->SetTilesWithDataAsset(Context.LookedAtLocation - BuildingComponent->GetGridOrigin(), FurnitureData ? FurnitureData->Blocks : TArray<FIntVector2>{ FIntVector2::ZeroValue }, false);

		BuildingComponent->SetPreviewMesh(nullptr, Freeform);

		BuildingComponent->SyncPlacementRotation(BuildingComponent->GetPreviewRotation());
	}

	return true;
}

bool UBuildableComponent::PickUp(const FPlayerContext& Context)
{
	if (Context.HolderComponent->IsHolding())
		return false;
	UBuildingSubsystem* BuildingSubsystem = GetWorld()->GetSubsystem<UBuildingSubsystem>();
	if (!BuildingSubsystem) return false;
	if (!Context.BuildingComponent->IsInBuildMode()) return false;

	if(!Freeform)
		// This is supposed to broadcast the change to all clients
		SyncGridState(Context.LookedAtActor->GetActorLocation() - Context.BuildingComponent->GetGridOrigin(), FurnitureData ? FurnitureData->Blocks : TArray<FIntVector2>{FIntVector2::ZeroValue}, true);

	return Super::PickUp(Context);
}

bool UBuildableComponent::Drop(const FPlayerContext& Context)
{
	if (!Context.BuildingComponent->IsInBuildMode()) return false;
	
	UBuildingSubsystem* BuildingSubsystem = GetWorld()->GetSubsystem<UBuildingSubsystem>();
	if (!BuildingSubsystem) return false;

	if(!Freeform && !BuildingSubsystem->CanPlaceFurniture(Context.LookedAtLocation - Context.BuildingComponent->GetGridOrigin(), FurnitureData ? FurnitureData->Blocks : TArray<FIntVector2>{ FIntVector2::ZeroValue }))
		return false;

	FPlayerContext NewContext(Context);

	// This is supposed to broadcast the change to all clients

	if (!Freeform)
	{
		SyncGridState(Context.LookedAtLocation - Context.BuildingComponent->GetGridOrigin(), FurnitureData ? FurnitureData->Blocks : TArray<FIntVector2>{ FIntVector2::ZeroValue }, true);
		NewContext.LookedAtLocation = BuildingSubsystem->GetClosestLocation(Context.LookedAtLocation - Context.BuildingComponent->GetGridOrigin()) + Context.BuildingComponent->GetGridOrigin();
	}

	bool bSuccess = Super::Drop(NewContext);
	
	//Reset rotation
	GetOwner()->GetComponentByClass<UStaticMeshComponent>()->SetRelativeRotation(Context.BuildingComponent->GetPreviewRotation());

	return bSuccess;
}

void UBuildableComponent::SyncGridState_Implementation(const FVector& Location, const TArray<FIntVector2>& Blocks, bool IsAvailable)
{
	UBuildingSubsystem* BuildingSubsystem = GetWorld()->GetSubsystem<UBuildingSubsystem>();
	if (!BuildingSubsystem) return;

	BuildingSubsystem->SetTilesWithDataAsset(Location, Blocks, IsAvailable);
}
