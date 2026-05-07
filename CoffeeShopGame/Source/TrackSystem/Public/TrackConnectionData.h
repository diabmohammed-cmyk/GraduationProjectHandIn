#pragma once
#include "TrackConnectionData.generated.h"

class UTrackSplineComponent;

USTRUCT()
struct FTrackConnectionData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	UTrackSplineComponent* OtherSpline = nullptr;

	UPROPERTY(EditAnywhere)
	int EndPointIndex = -1;
};