// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ResourceRegistry.generated.h"

class ACoffeeShopPlayerState;

/**
 * 
 */

USTRUCT(BlueprintType)
struct FBalanceHistory
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FString Context;

	UPROPERTY(BlueprintReadOnly)
	float Amount = 0;
};

UCLASS()
class COFFEESHOPGAME_API UResourceRegistry : public UGameInstanceSubsystem
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBalanceChangedSignature, float, NewBalance);

public:
	UFUNCTION(BlueprintCallable)
	void AddToBalance(float aAmount, FString Context = "");

	UFUNCTION(BlueprintCallable)
	void SetBalance(float NewBalance, FString Context = "");

	void SetBalanceInternal(float NewBalance, FString Context);

	UFUNCTION(BlueprintCallable, BlueprintPure)
	float GetBalance();

	void SetPlayerState(ACoffeeShopPlayerState* PlayerState);

	UFUNCTION(BlueprintCallable, BlueprintPure)
	TArray<FBalanceHistory> GetIncomeHistory() const;
	UFUNCTION(BlueprintCallable, BlueprintPure)	
	TArray<FBalanceHistory> GetExpenseHistory() const;
	UFUNCTION(BlueprintCallable)
	void ClearIncomeHistory();
	UFUNCTION(BlueprintCallable)
	void ClearExpenseHistory();

public:
	UPROPERTY(BlueprintAssignable, EditAnywhere)
	FOnBalanceChangedSignature OnBalanceChangedDelegate;

private:
	float Balance;

	UPROPERTY()
	TMap<FString, float> IncomeHistory;

	UPROPERTY()
	TMap<FString, float> ExpenseHistory;

	UPROPERTY();
	ACoffeeShopPlayerState* LocalPlayerState;
};
