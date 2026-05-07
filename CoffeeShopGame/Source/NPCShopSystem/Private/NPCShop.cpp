// Fill out your copyright notice in the Description page of Project Settings.

#include "NPCShopSystem/Public/NPCShop.h"


// Sets default values
ANPCShop::ANPCShop()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

//moha: initial (spelling mistake having two Ns)
void ANPCShop::InnitialSetup()
{
	if (!DataTable)
	{
		UE_LOG(LogTemp, Error, TEXT("DataTable is NULL in NPCShop"));
		return;
	}

	//moha: "DataTable->GetAllRows();" --> could use this instead of getting all names and finding the rows with those names
	RowNames = DataTable->GetRowNames();

	for (FName name : RowNames)
	{
		FItemArrayWrapper ItemArray;

		FShopCatalog* Row = DataTable->FindRow<FShopCatalog>(name, TEXT("NPCShop: ItemArray"));
		

		if (Row && Row->PriceRanges.Num() > 0)
		{
			const FShopPriceRanges& PriceRange = Row->PriceRanges[Low];
			if (PriceRange.LowRange.Num() > 0)
			{
				for (FItemStruct ItemStruct : PriceRange.LowRange)
				{
					ItemArray.Items.Add(ItemStruct);
				}
			}
		}
		
		ActiveItemPool.Add(name, ItemArray);
	}
	
	RestockItems();

	SubscribeToEvents();
}


// Called when the game starts or when spawned
void ANPCShop::BeginPlay()
{
	Super::BeginPlay();

	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &ANPCShop::InnitialSetup, 5.0f, false);
}

//Here <-----------------------------------------------------------------------------X
void ANPCShop::SpawnRandomItemAt(AItemSpawnPoint* SpawnPoint)
{
	if (SpawnPoint == nullptr)
	{
		return;
	}
	
	FName RowName = SpawnPoint->ShopCategory.RowName;
	
	if (ActiveItemPool.Contains(RowName))
	{
		if (ActiveItemPool[RowName].Items.IsEmpty())
		{
			return;
		}
		int32 RandomIndex = FMath::RandRange(0, ActiveItemPool[RowName].Items.Num() - 1);
		
		if (YesterdaysItems.Contains(ActiveItemPool[RowName].Items[RandomIndex]))
		{
			for (int32 i = 0; i < YesterdaysItems[ActiveItemPool[RowName].Items[RandomIndex]]; i++)
			{
				int32 NewRandomIndex = FMath::RandRange(0, ActiveItemPool[RowName].Items.Num() - 1);
				if (!YesterdaysItems.Contains(ActiveItemPool[RowName].Items[NewRandomIndex]))
				{
					RandomIndex = NewRandomIndex;
					break;
				}
			}
		}
		
		//Adds Item to Todays ItemList
		if (TodaysItems.Contains(ActiveItemPool[RowName].Items[RandomIndex]))
		{
			TodaysItems[ActiveItemPool[RowName].Items[RandomIndex]] += 1;
		}
		else
		{
			TodaysItems.Add(ActiveItemPool[RowName].Items[RandomIndex], 1);
		}
		
		SpawnPoint->CurrentItem = ActiveItemPool[RowName].Items[RandomIndex].Item;
		SpawnPoint->SetItemPrice(ActiveItemPool[RowName].Items[RandomIndex].Price);
		SpawnPoint->SetItemDisplayName(ActiveItemPool[RowName].Items[RandomIndex].DisplayName);
		SpawnPoint->SpawnItem();
	}
}

void ANPCShop::SubscribeToEvents()
{
	if (RotatingItemSpawnPoints.Num() > 0)
	{
		for (int i = 0; i < RotatingItemSpawnPoints.Num(); i++)
		{
			if (RotatingItemSpawnPoints[i])
			{
				RotatingItemSpawnPoints[i]->OnItemPurchased.AddDynamic(this, &ANPCShop::IncreaseStoreFunds);
			}
		}
	}

	if (StaticItemSpawnPoints.Num() > 0)
	{
		for (int i = 0; i < StaticItemSpawnPoints.Num(); i++)
		{
			if (StaticItemSpawnPoints[i])
			{
				StaticItemSpawnPoints[i]->OnItemPurchased.AddDynamic(this, &ANPCShop::IncreaseStoreFunds);
			}
		}
	}
}

void ANPCShop::RotateStock()
{
	if (RotatingItemSpawnPoints.Num() > 0)
	{
		
		for (int i = 0; i < RotatingItemSpawnPoints.Num(); i++)
		{
			SpawnRandomItemAt(RotatingItemSpawnPoints[i]);
		}
	}
}


void ANPCShop::RestockItems()
{
	if (!HasAuthority()) return;
	
	if (StaticItemSpawnPoints.Num() > 0)
	{
		YesterdaysItems = TodaysItems;
		TodaysItems.Empty();
		for (int i = 0; i < StaticItemSpawnPoints.Num(); i++)
		{
			if (StaticItemSpawnPoints[i] && StaticItemSpawnPoints[i]->GetCurrentItem())
			{
				StaticItemSpawnPoints[i]->SpawnItem();
			}
		}
	}
	RotateStock();

	
}

void ANPCShop::IncreaseStoreFunds(float MoneySpent)
{
	TotalMoneySpentAtStore += MoneySpent;
}

void ANPCShop::DonateMoneyToStore(float MoneyDonated)
{
	TotalMoneyDonated += MoneyDonated;
}