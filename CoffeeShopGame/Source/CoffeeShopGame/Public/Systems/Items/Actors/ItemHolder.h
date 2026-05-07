#pragma once

#include "CoreMinimal.h"
#include "InteractableActor.h"
#include "Core/Data/Interfaces/Interactable.h"
#include "GameFramework/Actor.h"
#include "ItemHolder.generated.h"

class UBoxComponent;
class UItemPromptComponent;
class UHighlightComponent;

UCLASS()
class COFFEESHOPGAME_API AItemHolder : public AInteractableActor
{
	GENERATED_BODY()
	
	AItemHolder();

	virtual void BeginPlay() override;
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	AActor* GetActorAtSpot();

	
protected:
	//Variables --> Editable
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category= "Settings")
	FName OwnSocket = "own_item_socket";
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category= "Settings")
	TSubclassOf<AActor> ActorToSpawnAsAttached;
	
	//Variables --> Hidden, Components
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	USceneComponent* Root = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* SpotCollider = nullptr;
	
	//Variables --> Hidden, Visible
	UPROPERTY(Replicated, ReplicatedUsing=OnRep_ItemAtSpotUpdate)
	TObjectPtr<UHeldItem> ItemAtSpot = nullptr;

	UPROPERTY(Replicated)
	bool HoldingAnItem = false;
	
	UPROPERTY(Replicated)
	bool SwitchingItems = false;

	
	//Interface
	virtual void Local_StartHover_Implementation(FPlayerContext PlayerContext) override;
	virtual void Local_TickHover_Implementation(FPlayerContext Context, float DeltaTime) override;
	virtual void Local_EndHover_Implementation(FPlayerContext Context) override;
	virtual bool Server_StartInteraction_Implementation(EActionId ActionId, FPlayerContext Context) override;

	
	//Methods	
	UFUNCTION()
	virtual bool PlaceItem(UHolderComponent* HolderComponent);
	
	UFUNCTION()
	virtual bool PlaceItemActor(AActor* ItemToPlace);

	UFUNCTION()
	virtual bool TakeItem(UHolderComponent* HolderComponent);

	UFUNCTION()
	virtual bool SwitchItem(UHolderComponent* HolderComponent);
	
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_UpdatePrimitiveComponentPhysicsAndCollision(UPrimitiveComponent* PrimitiveComponent, bool bHadPhysics, bool bPhysicsOn, ECollisionEnabled::Type Col);
	

	//Methods --> Replication, OnRep
	UFUNCTION()
	void OnRep_ItemAtSpotUpdate(UHeldItem* LastItemAtSpot);
	UFUNCTION()
	void CollisionSettingUponNormalItemInteraction(UHeldItem* LastItemAtSpot);
	UFUNCTION()
	void CollisionSettingUponItemSwitching(UHeldItem* LastItemAtSpot);
	

	//Methods --> Replication, Setup
	//explanation: where you record properties of your actor class that you want to replicate
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	UFUNCTION()	//explanation: create replicated stuff on Server
	void BeginPlaySetupForReplicatedObjects();
};
