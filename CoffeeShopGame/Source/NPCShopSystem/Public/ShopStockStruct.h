// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ShopStockStruct.generated.h"

USTRUCT()
struct FItemStruct : public FTableRowBase
{
	GENERATED_BODY()

public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> Item;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Price = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString DisplayName;

	FORCEINLINE bool operator==(const FItemStruct& Other) const
	{
		return Item == Other.Item && Price == Other.Price;
	}
	
	FORCEINLINE friend uint32 GetTypeHash(const FItemStruct& Item)
	{
		int32 ItemHash = GetTypeHash(Item.Item);
		int32 PriceHash = GetTypeHash(Item.Price);
		return HashCombine(ItemHash, PriceHash);
	}
};

USTRUCT()
struct FShopPriceRanges : public FTableRowBase
{
	GENERATED_BODY()

public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FItemStruct> LowRange;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FItemStruct> MidRange;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FItemStruct> HighRange;
};

USTRUCT(BlueprintType)
struct FShopCatalog : public FTableRowBase
{
	GENERATED_BODY()

public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FShopPriceRanges> PriceRanges;
};
