// Fill out your copyright notice in the Description page of Project Settings.


#include "AIWorldSubsystem.h"

#include "CoffeeShopGame/Customer/Misq/BrowsingPoint.h"


//use key to arry map
void UAIWorldSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{	
	Super::OnWorldBeginPlay(InWorld);
}

void UAIWorldSubsystem::GetBrowsingPoints(TArray<ABrowsingPoint*>& OutBrowsingPoints) const
{
	OutBrowsingPoints.Reset();
	for (auto BrowsingPoint : BrowsingPoints)
	{
		OutBrowsingPoints.Add(BrowsingPoint);
	}
}

void UAIWorldSubsystem::RegisterBrowsingPoint(ABrowsingPoint* BrowsingPoint)
{
	if (IsValid(BrowsingPoint))
		BrowsingPoints.Add(BrowsingPoint);
}

