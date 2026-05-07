// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/Building System/Components/BuildingComponent.h"
#include "Core/Framework/Subsystems/LookTraceSubsystem.h"
#include "Systems/Building System/Actors/Furniture.h"
#include "Systems/Building System/Subsystems/BuildingSubsystem.h"
#include "Systems/Building System/Actors/GridVisualizer.h"
#include "Kismet/GameplayStatics.h"
#include "Systems/Building System/Components/BuildableComponent.h"
#include "Systems/Building System/Components/BuildingHighlightComponent.h"

// Sets default values for this component's properties
UBuildingComponent::UBuildingComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	// ...
}


// Called when the game starts
void UBuildingComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	Player = Cast<APawn>(GetOwner());
	if (Player) Controller = Player->GetController();

	TraceSubsystem = GetWorld()->GetSubsystem<ULookTraceSubsystem>();

	BuildingSubsystem = GetWorld()->GetSubsystem<UBuildingSubsystem>();
	GridVisualizer = Cast<AGridVisualizer>(UGameplayStatics::GetActorOfClass(GetWorld(), AGridVisualizer::StaticClass()));

	if (!Player->IsLocallyControlled())
		return;

	PreviewActor = GetWorld()->SpawnActor<APreviewActor>(PreviewActorClass);
}


// Called every frame
void UBuildingComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); 

	if (!bHavePreview || !Player->IsLocallyControlled())
		return;

	FVector TraceHitLocation = TraceSubsystem->GetLocationFromLineTrace(Controller);

	FVector PreviewLocation;

	if (!BuildingSubsystem)
	{
		PlaceLocation = TraceHitLocation;
	}

	FVector ActorLocation = GridVisualizer->GetActorLocation();
	if (!bFreeform)
	{
		if (BuildingSubsystem->GetClosestLocation(TraceHitLocation - ActorLocation, PlaceLocation))
		{
			PlaceLocation += FVector(ActorLocation.X, ActorLocation.Y, TraceHitLocation.Z);
			PreviewLocation = PlaceLocation + (FurnitureData ? FurnitureData->OffsetFromOrigin : FVector::ZeroVector);
		}
	}
	else
	{
		PlaceLocation = TraceHitLocation;
		PreviewLocation = PlaceLocation;
	}

	PreviewActor->SetActorLocation(PreviewLocation);

	if (!bFreeform)
	{
		bool CanPlace = BuildingSubsystem->CanPlaceFurniture(PlaceLocation - ActorLocation, FurnitureData ? FurnitureData->Blocks : TArray<FIntVector2>{ FIntVector2::ZeroValue });
		PreviewActor->SetCanPlacePreview(CanPlace);
		GridVisualizer->UpdatePlacableStatus(CanPlace);

		GridVisualizer->UpdatePreviewMeshLocation(PlaceLocation);
	}
}

void UBuildingComponent::SetBuildableComponent(UBuildableComponent* InBuilable)
{
	HoveredBuildable = InBuilable;
}

void UBuildingComponent::SetHightlightComponent(UBuildingHighlightComponent* InBuildableHighlight)
{
	BuildableHighlight = InBuildableHighlight;
}

void UBuildingComponent::SetPreviewMesh(UFurnitureData* InFurnitureData, bool InFreeform)
{
	if (!Player->IsLocallyControlled())
		return;

	FurnitureData = InFurnitureData;
	bFreeform = InFreeform;	
	bHavePreview = InFurnitureData != nullptr;

	if (!bHavePreview)
	{
		PreviewActor->SetActorHiddenInGame(true);
		GridVisualizer->EnablePreview(false);
	}
	else
	{
		PreviewActor->SetActorHiddenInGame(false);
		PreviewActor->SetMesh(InFurnitureData->Mesh);
		PreviewActor->SetActorScale3D(InFurnitureData->Scale);
		PreviewActor->SetCanPlacePreview(true);

		if (!bFreeform)
		{
			GridVisualizer->UpdatePreviewMesh(InFurnitureData);
			GridVisualizer->EnablePreview(true);
		}
	}
}

void UBuildingComponent::SetPreviewMesh(UStaticMesh* Mesh, FRotator Rotation, FVector Scale, bool InFreeform)
{
	if (!Player->IsLocallyControlled())
		return;

	bFreeform = InFreeform;
	bHavePreview = Mesh != nullptr;

	if (!bHavePreview)
	{
		PreviewActor->SetActorHiddenInGame(true);
		GridVisualizer->EnablePreview(false);
	}
	else
	{
		PreviewActor->SetActorHiddenInGame(false);
		PreviewActor->SetMesh(Mesh);
		PreviewActor->SetActorRotation(Rotation);
		PreviewRotation = Rotation;
		PreviewActor->SetActorScale3D(Scale);
		PreviewActor->SetCanPlacePreview(true);

		if (!bFreeform)
		{
			GridVisualizer->UpdatePreviewMesh(TArray<FIntVector2>{FIntVector2::ZeroValue});
			GridVisualizer->EnablePreview(true);
		}
	}
}

FVector UBuildingComponent::GetGridOrigin()
{
	return GridVisualizer->GetActorLocation();
}

void UBuildingComponent::RotatePreview(float DeltaTime)
{
	if(!bHavePreview || !Player->IsLocallyControlled())
		return;

	if (bFreeform)
	{
		PreviewRotation = PreviewActor->GetActorRotation();
		PreviewRotation.Yaw += RotateSpeed * DeltaTime;
		PreviewActor->SetActorRotation(PreviewRotation);
	}
	else if (!bTriggered)
	{
		PreviewRotation.Yaw += 90.f;
		PreviewActor->SetActorRotation(PreviewRotation);
		bTriggered = true;
	}
}

void UBuildingComponent::SetBuildMode(bool InBuildMode)
{
	bInBuildMode = InBuildMode;

	if (HoveredBuildable)
	{
		FPlayerContext Context;
		Context.BuildingComponent = this;
		if (bInBuildMode)
		{
			HoveredBuildable->Local_StartHover_Implementation(Context);
			BuildableHighlight->EnableHighlight();
		}
		else
		{
			UBuildableComponent* TempPtr = HoveredBuildable;
			HoveredBuildable->Local_EndHover_Implementation(Context);
			BuildableHighlight->DisableHighlight();
			HoveredBuildable = TempPtr;
		}
	}

	if (!GetOwner()->HasAuthority())
		SyncBuildMode(bInBuildMode);
}

void UBuildingComponent::SyncBuildMode_Implementation(bool InBuildMode)
{
	bInBuildMode = InBuildMode;
}

void UBuildingComponent::SyncPlacementRotation_Implementation(FRotator NewRotation)
{
	PreviewRotation = NewRotation;
}


