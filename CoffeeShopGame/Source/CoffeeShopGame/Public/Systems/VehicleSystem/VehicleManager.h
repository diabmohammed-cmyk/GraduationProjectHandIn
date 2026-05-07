// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimeStructs.h"
#include <TrackSplineComponent.h>
#include "VehicleSpawnData.h"
#include "VehicleManager.generated.h"

class AVehicle;
class APathMap;

UCLASS()
class COFFEESHOPGAME_API AVehicleManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AVehicleManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void DeactivateCar(AVehicle* Car);

private:
	UPROPERTY()
	TArray<AVehicle*> VehiclePool;

	UPROPERTY()
	TArray<AVehicle*> ActiveVehicles;

	UPROPERTY(EditAnywhere, meta = (AllowPrivateAccess = true))
	APathMap* PathMap;
	UPROPERTY()
	TArray<UTrackSplineComponent*> AvailablePaths;

	TArray<int> RandIndex;

	UPROPERTY(EditAnywhere, meta = (AllowPrivateAccess = true))
	TSubclassOf<AVehicle> VehicleClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	int PoolSize;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	int SpawnAmount;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	float SpawnDelay;
	float Timer = 10000;

	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	float Efficiency = 1;

	UPROPERTY(EditAnywhere)
	TArray<FVehicleSpawnData> VehicleSpawnData;
};
