// Fill out your copyright notice in the Description page of Project Settings.

#include "Customer.h"

#include "CoffeeShopGame/Managers/LoopManagementSubsystem.h"
#include "GOAPSystem/AI/Interface/Interractable.h"
#include "Net/UnrealNetwork.h"
#include "Systems/ResourceConversionSystem/Subsystems/ResourceConverterSubsystem.h"

DEFINE_LOG_CATEGORY_STATIC(CoffeeNet, Log, All);

ACustomer::ACustomer()
{
	bReplicates = true;
	TimerComponent = CreateDefaultSubobject<UTimerComponent>(TEXT("TimerComponent"));
}

void ACustomer::BeginPlay()
{
	Super::BeginPlay();

	LoopManagementSubsystem = GetWorld()->GetSubsystem<ULoopManagementSubsystem>();
}

bool ACustomer::Server_StartInteraction_Implementation(EActionId ActionId, FPlayerContext Context)
{
	if (!Context.Interactor->IsInCounterArea())
		return false;

	ProcessInteractionOnServer(ActionId);
	return IInteractable::Server_StartInteraction_Implementation(ActionId, Context);
}

bool ACustomer::Local_StartInteraction_Implementation(EActionId ActionId, FPlayerContext Context)
{
	if (!Context.Interactor->IsInCounterArea())
		return false;

	ProcessInteractionOnServer(ActionId);
	return IInteractable::Local_StartInteraction_Implementation(ActionId, Context);
}

void ACustomer::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!HasAuthority())
	{
		return;
	}

	TArray<AActor*> OverlappingActors;
	GetOverlappingActors(OverlappingActors, ACustomer::StaticClass());

	bool bBumped = false;
	for (AActor* Other : OverlappingActors)
	{
		if (Other == this) continue;

		FVector PushDirection = GetActorLocation() - Other->GetActorLocation();
		PushDirection.Z = 0.f;
		float Distance = PushDirection.Size();
		PushDirection.Normalize();
		float PushStrength = FMath::Clamp(1.f - (Distance / PushRadius), 0.f, 1.f);
		GetCharacterMovement()->AddInputVector(PushDirection * PushStrength * PushForce * DeltaSeconds);

		// If we are close enough, consider it a bump
		if (PushStrength > 0.0f)
		{
			bBumped = true;
		}
	}

	// Handle bump event with cooldown
	if (bBumped)
	{
		float CurrentTime = GetWorld()->GetTimeSeconds();
		if (CurrentTime - LastBumpTime >= BumpCooldown)
		{
			OnAIBumped.Broadcast();
			LastBumpTime = CurrentTime;
		}
	}
}

void ACustomer::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ACustomer, DesiredDrink);
}

void ACustomer::ProcessInteractionOnServer(EActionId ActionId)
{
	if (ActionId != EActionId::E) return;
	
	if (!HasAuthority())
	{
		return;
	}

	OnInteractionReceived.Broadcast(this);
}

void ACustomer::GenerateDrinkOrder()
{
	if (!HasAuthority())
	{
		return;
	}
		
	// Get a random enum value between first and last
	DesiredDrink = GetWorld()->GetGameInstance()->GetSubsystem<UResourceConverterSubsystem>()->GetRandomAvailableContentType();
	
	OnDrinkGenerated.Broadcast(DesiredDrink);
}

EContentType ACustomer::GetDrinkOrder() const
{
	return DesiredDrink;
}

void ACustomer::EnterQueue()
{	
	if (!LoopManagementSubsystem)
	{
		return;
	}

	AQueue* Queue = LoopManagementSubsystem->GetQueueReference();
	if (!Queue)
	{
		return;
	}

	if (Queue->GetClass()->ImplementsInterface(UGOAPInteractable::StaticClass()))
	{
		IGOAPInteractable::Execute_Interact(Queue, this);
	}
}
