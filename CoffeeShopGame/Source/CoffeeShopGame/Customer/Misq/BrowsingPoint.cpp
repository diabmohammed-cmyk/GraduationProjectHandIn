// Fill out your copyright notice in the Description page of Project Settings.


#include "BrowsingPoint.h"

#include "CoffeeShopGame/Managers/AIWorldSubsystem.h"


// Sets default values
ABrowsingPoint::ABrowsingPoint()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	
}

// Called when the game starts or when spawned
void ABrowsingPoint::BeginPlay()
{
	Super::BeginPlay();
	
	GetWorld()->GetSubsystem<UAIWorldSubsystem>()->RegisterBrowsingPoint(this);
}
