// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/Framework/PlayerStates/CoffeeShopPlayerState.h"
#include "Core/Framework/Subsystems/ResourceRegistry.h"

void ACoffeeShopPlayerState::BeginPlay()
{
	ResourceRegistry = GetWorld()->GetGameInstance()->GetSubsystem<UResourceRegistry>();

	if (ResourceRegistry)
		ResourceRegistry->SetPlayerState(this);
}

void ACoffeeShopPlayerState::SyncBalanceToServer_Implementation(float Amount, ESyncAction SyncAction, const FString& Context)
{
	float NewBalance;
	float CurrentBalance = ResourceRegistry->GetBalance();

	switch (SyncAction)
	{
	case ESyncAction::Set:
		NewBalance = Amount;
		break;
	case ESyncAction::Add:
		NewBalance = CurrentBalance + Amount;
		break;
	}

	SyncBalanceToClient(NewBalance, Context);
}

void ACoffeeShopPlayerState::SyncBalanceToClient_Implementation(float Amount, const FString& Context)
{
	ResourceRegistry->SetBalanceInternal(Amount, Context);
}