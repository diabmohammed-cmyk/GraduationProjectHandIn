// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Systems/Building System/Actors/PreviewActor.h"

#include "BuildingComponent.generated.h"

class ULookTraceSubsystem;
class UBuildingSubsystem;
class UBuildableComponent;
class UBuildingHighlightComponent;
class AGridVisualizer;
class UFurnitureData;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class COFFEESHOPGAME_API UBuildingComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UBuildingComponent();

protected: 
	// Called when the game starts
	virtual void BeginPlay() override;
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	void SetBuildableComponent(UBuildableComponent* InBuilable);
	void SetHightlightComponent(UBuildingHighlightComponent* InBuildableHighlight);
	UFUNCTION()
	void SetPreviewMesh(UFurnitureData* InFurnitureData, bool InFreeform);
	void SetPreviewMesh(UStaticMesh* Mesh, FRotator Rotation = FRotator::ZeroRotator, FVector Scale = FVector::ZeroVector, bool InFreeform = false);
	FVector GetGridOrigin();
	UFUNCTION(BlueprintCallable)
	void RotatePreview(float DeltaTime);
	FRotator GetPreviewRotation() { return PreviewRotation; }
	UFUNCTION(Server, Reliable)
	void SyncPlacementRotation(FRotator NewRotation);

	UFUNCTION(BlueprintCallable)
	bool HavePreview()	{
		return bHavePreview;
	}

	bool IsInBuildMode() {
		return bInBuildMode;
	}

	UFUNCTION(Server, Reliable)
	void SyncBuildMode(bool InBuildMode);

	UFUNCTION(BlueprintCallable)
	void SetBuildMode(bool InBuildMode);

private:
	UPROPERTY()
	APawn* Player; 

	UPROPERTY()
	AGridVisualizer* GridVisualizer;

	UPROPERTY()
	UFurnitureData* FurnitureData;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<APreviewActor> PreviewActorClass;

	UPROPERTY()
	APreviewActor* PreviewActor;

	// A reference to the hovered buildable so I can force turn on/off highlight
	UPROPERTY()
	UBuildableComponent* HoveredBuildable;
	UPROPERTY()
	UBuildingHighlightComponent* BuildableHighlight;

	UPROPERTY()
	ULookTraceSubsystem* TraceSubsystem;

	//Variables --> General
	UPROPERTY()
	AController* Controller = nullptr;

	UPROPERTY()
	UBuildingSubsystem* BuildingSubsystem;

	bool bHavePreview = false;
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	bool bInBuildMode = false;

	UPROPERTY()
	FVector PlaceLocation;

	bool bFreeform = false;

	UPROPERTY(EditAnywhere)
	float RotateSpeed;

	UPROPERTY(Transient)
	FRotator PreviewRotation;

	UPROPERTY(Transient, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	bool bTriggered = false;
};
