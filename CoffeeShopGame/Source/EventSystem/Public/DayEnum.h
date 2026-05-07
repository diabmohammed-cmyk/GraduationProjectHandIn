// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class EDayEnum : uint8
{
	Invalid,
	Monday,
	Tuesday,
	Wednesday,
	Thursday,
	Friday,
	Saturday,
	Sunday
};

UENUM(BlueprintType, meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class EBitMaskDayEnum : uint8
{
	None = 0 UMETA(Hidden),
	Monday = 1 << 0,
	Tuesday = 1 << 1,
	Wednesday = 1 << 2,
	Thursday = 1 << 3,
	Friday = 1 << 4,
	Saturday = 1 << 5,
	Sunday = 1 << 6
};