#pragma once

#include "CoreMinimal.h"
#include "Core/Data/Interfaces/Interactable.h"
#include "Systems/PickupDropSystem/HolderComponent/HoldableComponent.h"
#include "BuildableComponent.generated.h"

class UFurnitureData;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UBuildableComponent : public UHoldableComponent
{
	GENERATED_BODY()

public: 
	virtual void BeginPlay() override;

	virtual void Local_StartHover_Implementation(FPlayerContext Context) override;
	virtual void Local_EndHover_Implementation(FPlayerContext Context) override;

	virtual bool Local_StartInteraction_Implementation(EActionId ActionId, FPlayerContext Context) override;

	virtual bool PickUp(const FPlayerContext& Context) override;
	virtual bool Drop(const FPlayerContext& Context) override;

	UFUNCTION(NetMulticast, Reliable)
	void SyncGridState(const FVector& Location, const TArray<FIntVector2>& Blocks, bool IsAvailable);

	UFUNCTION(BlueprintCallable, BlueprintPure)
	UFurnitureData* GetData() { return FurnitureData; };
protected:
private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	UFurnitureData* FurnitureData;

	UPROPERTY()
	UStaticMeshComponent* MeshComponent;

	UPROPERTY(EditAnywhere)
	bool Freeform = false;
};