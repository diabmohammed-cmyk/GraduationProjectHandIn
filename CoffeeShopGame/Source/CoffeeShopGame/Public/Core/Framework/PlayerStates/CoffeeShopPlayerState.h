// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "CoffeeShopPlayerState.generated.h"

class UResourceRegistry;

UENUM()
enum class ESyncAction : uint8
{
	Set,
	Add
};

UENUM()
enum class EBalanceHistory : uint8
{
	Income,
	Expenses
};

/**
 * 
 */
UCLASS()
class COFFEESHOPGAME_API ACoffeeShopPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay() override;

	UFUNCTION(NetMulticast, Reliable)
	void SyncBalanceToClient(float Amount, const FString& Context);

	UFUNCTION(Server, Reliable)
	void SyncBalanceToServer(float Amount, ESyncAction SyncAction, const FString& Context);

	FString GetPlayerName() { return PlayerName; };

private:
	UPROPERTY();
	UResourceRegistry* ResourceRegistry;

	UPROPERTY(BlueprintReadWrite, Transient, meta = (AllowPrivateAccess = true))
	FString PlayerName;
};
