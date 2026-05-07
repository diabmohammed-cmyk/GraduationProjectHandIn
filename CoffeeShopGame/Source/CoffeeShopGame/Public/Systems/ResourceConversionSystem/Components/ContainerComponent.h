#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Systems/ResourceConversionSystem/Enums/ResourceType.h"
#include "Systems/ResourceConversionSystem/Structs/ResourceAmount.h"
#include "Systems/ResourceConversionSystem/Subsystems/ResourceConverterSubsystem.h"
#include "Systems/PickupDropSystem/HolderComponent/HolderComponent.h"
#include "ContainerComponent.generated.h"
class UContainerObject;
class ULookTraceSubsystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAddVolume, bool, bSuccess, float, PouredVolume);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPourIntoEmptySpot, float, PouredVolume);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnContainerEmpty);


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class COFFEESHOPGAME_API UContainerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	//Setup (todo: sort this part out a lil bit)
	UContainerComponent();
	
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	bool SetupContainerData(UContainerData* ContainerData);


	//Tick
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	
	//Methods --> pouring
	UFUNCTION(BlueprintCallable)
	void PourIntoMovedOverTargetStart(UHolderComponent* HolderCompForPourer, AActor* PourTargetActor, float InPourRate);
	
	UFUNCTION(BlueprintCallable)
	void PourIntoMovedOverTargetStartWithSpecificPourer(UHolderComponent* HolderCompForPourer, AActor* Pourer, AActor* PourTargetActor, float InPourRate);

	UFUNCTION(BlueprintCallable)
	void PourIntoMovedOverTargetEnd(UHolderComponent* HolderCompForPourer);

	UFUNCTION(BlueprintCallable)
	void SetTotalPourRate(float InPourRate);
	
	UFUNCTION(BlueprintCallable)
	void PourDownTick(float DeltaTime);

	UFUNCTION(BlueprintCallable)
	void PourDownTickWithTracer(AActor* Tracer, float DeltaTime);
	
	UFUNCTION(BlueprintCallable)
	void PourIntoTargetTick(float DeltaTime, AActor* PourTarget);
	

	//Methods --> Conversion (Mix, Grind, Etc.)
	UFUNCTION(BlueprintCallable)
	bool TryMixContent();

	UFUNCTION(BlueprintCallable)
	void TryGrindContent();


	//Methods --> volume: setters, adders, removers, etc.
	// adders
	UFUNCTION(BlueprintCallable)
	bool TryAddVolume(EResourceType ResourceTypeToAdd, float Value, float& ExcessAmount, bool bPouringInto, bool IgnoreAcceptedResourceTypes);

	// removers
	UFUNCTION(BlueprintCallable)
	void RemoveVolumeSequentially(float Value);

	UFUNCTION(BlueprintCallable)
	TArray<FResourceAmount> TakeVolumeSequentially(float Value);
	
	UFUNCTION(BlueprintCallable)
	void RemoveSpecificVolume(EResourceType ResourceTypeToRemove, float Value, float& ExcessAmount);

	UFUNCTION(BlueprintCallable)
	void RemoveSpecificVolumeFromIndex(int ResourceIndexToRemoveFrom, float Value, float& ExcessAmount);

	// setters
	UFUNCTION(BlueprintCallable)
	void SetCurrentVolumeMap(TArray<FResourceAmount> InMap);
	
	UFUNCTION(BlueprintCallable)
	void ZeroVolume();

	UFUNCTION(BlueprintCallable)
	float ZeroSpecificVolume(EResourceType ResourceTypeToRemove);

	UFUNCTION(BlueprintCallable)
	float ZeroSpecificVolumeFromIndex(int ResourceIndexToRemoveFrom);

	
	//Methods --> getters
	UFUNCTION(BlueprintCallable, BlueprintPure)
	UContainerObject* GetContainerObject();
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	bool IsFull();
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	float GetMaxVolume();
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	float GetCurrentTotalVolume();

	UFUNCTION(BlueprintCallable, BlueprintPure)
	TArray<FResourceAmount> GetCurrentVolumeMap();

	UFUNCTION(BlueprintCallable, BlueprintPure)
	float GetCurrentVolumeOfResource(EResourceType ResourceType);

	UFUNCTION(BlueprintCallable, BlueprintPure)
	EResourceType GetPouringResourceType();


	//Methods --> AI
	UFUNCTION(BlueprintCallable, Category = "AI")
	bool IsAvailableForAI();

	UFUNCTION(BlueprintCallable, Category = "AI")
	void AIPickUp(bool pickedUp);

	
	//Delegates --> Variables, Attach/Detach Item
	UPROPERTY(BlueprintAssignable)
	FOnAddVolume OnAddVolume;

	UPROPERTY(BlueprintAssignable)
	FOnPourIntoEmptySpot OnPourIntoEmptySpot;

	UPROPERTY(BlueprintAssignable)
	FOnContainerEmpty OnContainerEmpty;

	UPROPERTY(BlueprintAssignable)
	FOnContainerEmpty OnContainerNonEmpty;

	

protected:
	//Variables --> Editable
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,	Category = "Settings | Not Data Settable | Container")
	TArray<FResourceAmount> StarterContents;

	UPROPERTY(EditAnywhere, BlueprintReadOnly,		Category = "Settings | Data Settable | Container")
	bool bAcceptsAllResources = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly,		Category = "Settings | Data Settable | Container")
	TArray<EResourceType> AcceptedResourceTypes;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly,		Category = "Settings | Data Settable | Container")
	float MaxVolume = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly,		Category = "Settings | Data Settable | Container")
	float DecayVolumeOverTimeRate = 0.0f;

	UPROPERTY(EditAnywhere,							Category = "Settings | Data Settable | Pouring")
	float StationaryPourRate = 1.0f;
	
	UPROPERTY(EditAnywhere,							Category = "Settings | Data Settable | Pouring")
	bool bCanBePouredInto = true;
	
	UPROPERTY(EditAnywhere,							Category = "Settings | Data Settable | Pouring")
	float HeightOverTargetUponPouringInto = 30.0f;
	
	UPROPERTY(EditAnywhere,							Category = "Settings | Data Settable | Pouring")
	float PourDownTraceLength = 200.0f;

	UPROPERTY(EditAnywhere,							Category = "Settings | Data Settable | Pouring")
	float PourDownTraceRadius = 1.0f;

	UPROPERTY(EditAnywhere,							Category = "Settings | Data Settable | Pouring")
	TEnumAsByte<ECollisionChannel> PourDownTraceChannel = ECollisionChannel::ECC_Visibility;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,	Category = "Settings | Data Settable | Pouring")
	bool bUseDefaultPouringResourceInsteadOfContents = true;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,	Category = "Settings | Data Settable | Pouring")
	EResourceType DefaultPouringResourceType = EResourceType::CoffeePowder;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,	Category = "Settings | Data Settable | Recipe")
	bool bConvertsResourcesToRecipe = false;

	
	//Variables --> Visible, Dynamic
	// setup
	UPROPERTY()
	bool bHasInitializedData = false;

	// continuous
	UPROPERTY(Replicated, VisibleInstanceOnly, Instanced, BlueprintReadWrite, Category=   "Values | Volume", meta = (ShowOnlyInnerProperties))
	TObjectPtr<UContainerObject> ContainerObject = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,				Category= "Values | Pouring")
	float TotalPourRate = 1.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,				Category= "Values | Pouring")
	AActor* PourTargetActorCached = nullptr;
	
	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly,	Category = "Values | AI")
	bool AIPickedUp = false;

	UPROPERTY()
	bool bBroadCastEmptyContainer = false;


	//Variables --> Hidden, Components and Subsystems
	UPROPERTY()
	ULookTraceSubsystem* LookTraceSubsystem = nullptr;

	UPROPERTY()
	UResourceConverterSubsystem* ResourceConverterSubsystem = nullptr;
	


	//Methods --> Setup (todo: sort this part out a lil bit)
	UFUNCTION()
	bool TryInitializeData();
	
	UFUNCTION()
	void InitializeData();


	//Methods --> Replication
	UFUNCTION()	//explanation: create replicated stuff on Server
	void SetupForReplicatedObjects();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
};
