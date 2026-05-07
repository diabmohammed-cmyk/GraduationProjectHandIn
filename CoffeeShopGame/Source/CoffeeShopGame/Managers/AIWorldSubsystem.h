// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "Subsystems/WorldSubsystem.h"
#include "AIWorldSubsystem.generated.h"

class ABrowsingPoint;
/**
 * Collective for all AI managers, stores references to everything the AI needs
 */
UCLASS()
class COFFEESHOPGAME_API UAIWorldSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	
	UFUNCTION(BlueprintCallable, Category = AIWorldSubsystem)
	void GetBrowsingPoints(TArray<ABrowsingPoint*>& OutBrowsingPoints) const;

	UFUNCTION(BlueprintCallable, Category = AIWorldSubsystem)
	void RegisterBrowsingPoint(ABrowsingPoint* BrowsingPoint);
	
private:
	TArray<TObjectPtr<ABrowsingPoint>> BrowsingPoints;
};
