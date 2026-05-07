#pragma once

#include "VehicleSpawnData.generated.h"

USTRUCT()
struct FVehicleSpawnData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	UStaticMesh* Mesh = nullptr;

	UPROPERTY(EditAnywhere)
	FFloatInterval MaxVelocityRange;

	UPROPERTY(EditAnywhere)
	FFloatInterval MaxAccelerationRange;

	UPROPERTY(EditAnywhere)
	FFloatInterval MaxDecelerationRange;
};