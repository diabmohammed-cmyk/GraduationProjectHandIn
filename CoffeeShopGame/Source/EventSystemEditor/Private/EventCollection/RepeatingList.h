#pragma once

#include "RepeatingList.generated.h"

USTRUCT(BlueprintType)
struct EVENTSYSTEMEDITOR_API FRepeatList
{
	GENERATED_BODY()

	FRepeatList() = default;

	UPROPERTY(EditAnywhere, EditFixedSize)
	TArray<bool> RepeatingDays = { false, false, false, false, false, false, false };
};