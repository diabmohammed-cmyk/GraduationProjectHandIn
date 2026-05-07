#pragma once

#include "CoreMinimal.h"
#include "CoffeeShopGame/Managers/LoopManagementSubsystem.h"
#include "Components/TimerComponent.h"
#include "Controllers/QueueController.h"
#include "Core/Data/Interfaces/Interactable.h"
#include "GOAPSystem/AI/Character/BaseAICharacter.h"
#include "Systems/ResourceConversionSystem/Enums/ContentType.h"
#include "Customer.generated.h"

//This should be a container for animations and goap related fields.
//Character should be a data container and generate for other managers and similar to listen to

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnterQueueSignature, AQueue*, queue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFirstInQueueSignature, AQueue*, queue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLeaveQueueSignature, AQueue*, queue);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInterractionRecievedSignature, ACustomer*, Customer);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOrderTakenSignature, EContentType, DrinkType);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDrinkOrderGeneratedSignature, EContentType, DrinkOrder);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTipGeneratedSignature, float, tipAmmount);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEnteredStoreSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStoreLeftSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStoreBrwosingSignature);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTableFoundSignature, AActor*, table);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnChairFoundSignature, AActor*, table);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAISatDownSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDrinkRecievedSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAIStoodUpSignature);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMoveStartedSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStartRoamingSignature);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAIBumpedSignature); // When the AI bumps into someone or another AI

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGotThirstySignature);

UCLASS()
class COFFEESHOPGAME_API ACustomer : public ABaseAICharacter, public IInteractable
{
public:
	virtual bool Server_StartInteraction_Implementation(EActionId ActionId, FPlayerContext Context) override;

	virtual bool Local_StartInteraction_Implementation(EActionId ActionId, FPlayerContext Context) override;

	virtual void Tick(float DeltaSeconds) override;

private:
	GENERATED_BODY()

public:
	ACustomer();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintReadWrite, VisibleAnywhere, Category = "Controller")
	AQueueController* QueueController;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Queue")
	bool bIsInQueue = false;
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Timer", meta = (AllowPrivateAccess = "true"))
	UTimerComponent* TimerComponent;
	
public:		
	//===================================================
	//================ Customer Actions =================
	//===================================================		
	UFUNCTION(BlueprintCallable, Category="Action|Order|Drink")
	void GenerateDrinkOrder();
	
	UFUNCTION(BlueprintCallable, Category="Action|Order|Drink")
	EContentType GetDrinkOrder() const;
	
	UFUNCTION(BlueprintCallable, Category = "Action|Queue")
	void EnterQueue();

	//===================================================
	//================ Soft Collision =================
	//===================================================	
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Soft Collision")
	float PushRadius = 80.f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Soft Collision")
	float PushForce = 150.f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Soft Collision")
	float BumpCooldown = 2.0f;
	
	//=======================================================
	//==================== Delegates =====================
	//=======================================================
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Queue")
	FOnEnterQueueSignature OnEnterQueue;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Queue")
	FOnFirstInQueueSignature OnFirstInQueue;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Queue")
	FOnLeaveQueueSignature OnLeaveQueue;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Interaction")
	FOnInterractionRecievedSignature OnInteractionReceived;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|DrinkOrder")
	FOnOrderTakenSignature OnOrderTaken;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|DrinkOrder")
	FOnDrinkOrderGeneratedSignature OnDrinkGenerated;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|DrinkOrder")
	FOnTipGeneratedSignature OnTipGenerated;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Store")
	FOnEnteredStoreSignature OnEnteredStore;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Store")
	FOnStoreLeftSignature OnStoreLeft;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Store")
	FOnStoreBrwosingSignature OnStoreBrowsing;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Table")
	FOnTableFoundSignature OnTableFound;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Table")
	FOnChairFoundSignature OnChairFound;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Action")
	FOnAISatDownSignature OnAISatDown;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Action")
	FOnDrinkRecievedSignature OnDrinkRecieved;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Action")
	FOnAIStoodUpSignature OnAIStoodUp;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Action")
	FOnMoveStartedSignature OnMoveStarted;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Action|Idle")
	FOnStartRoamingSignature OnStartRoaming;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|SoftCollision")
	FOnAIBumpedSignature OnAIBumped;

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Event|Mood")
	FOnGotThirstySignature OnGotThirsty;
	
private:	
	UFUNCTION()
	void ProcessInteractionOnServer(EActionId ActionId);
	
	UPROPERTY()
	ULoopManagementSubsystem* LoopManagementSubsystem;
	
	UPROPERTY(Replicated)
	EContentType DesiredDrink = EContentType::BasicCoffee;

    float LastBumpTime = -FLT_MAX;
};
