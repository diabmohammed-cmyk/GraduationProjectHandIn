// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/Framework/Subsystems/ResourceRegistry.h"
#include "Core/Framework/PlayerStates/CoffeeShopPlayerState.h"

void UResourceRegistry::AddToBalance(float aAmount, FString Context)
{
	if(aAmount == 0)
		return;

	LocalPlayerState->SyncBalanceToServer(aAmount, ESyncAction::Add, Context);
}

float UResourceRegistry::GetBalance()
{
	return Balance;
}

void UResourceRegistry::SetBalance(float NewBalance, FString Context)
{
	if(NewBalance == Balance)
		return;

	LocalPlayerState->SyncBalanceToServer(NewBalance, ESyncAction::Set, Context);
}

void UResourceRegistry::SetBalanceInternal(float NewBalance, FString Context)
{
	if(NewBalance > Balance)
	{
		IncomeHistory.FindOrAdd(Context) += NewBalance - Balance;
	}
	else if(NewBalance < Balance)
	{
		ExpenseHistory.FindOrAdd(Context) += Balance - NewBalance;
	}

	Balance = NewBalance;

	OnBalanceChangedDelegate.Broadcast(Balance);
}

void UResourceRegistry::SetPlayerState(ACoffeeShopPlayerState* PlayerState)
{
	LocalPlayerState = PlayerState;
}

TArray<FBalanceHistory> UResourceRegistry::GetIncomeHistory() const
{
	TArray<FBalanceHistory> History;
	for (const auto& Pair : IncomeHistory)
	{
		FBalanceHistory Entry;
		Entry.Context = Pair.Key;
		Entry.Amount = Pair.Value;
		History.Add(Entry);
	}
	return History;
}

TArray<FBalanceHistory> UResourceRegistry::GetExpenseHistory() const
{
	TArray<FBalanceHistory> History;
	for (const auto& Pair : ExpenseHistory)
	{
		FBalanceHistory Entry;
		Entry.Context = Pair.Key;
		Entry.Amount = Pair.Value;
		History.Add(Entry);
	}
	return History;
}

void UResourceRegistry::ClearIncomeHistory()
{
	IncomeHistory.Empty();
}

void UResourceRegistry::ClearExpenseHistory()
{
	ExpenseHistory.Empty();
}
