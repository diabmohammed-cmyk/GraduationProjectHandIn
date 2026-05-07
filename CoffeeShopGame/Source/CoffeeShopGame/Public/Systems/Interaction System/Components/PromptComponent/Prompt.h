#pragma once

#include "CoreMinimal.h"
#include "Systems/Interaction System/Enums/ActionId.h"
#include "Prompt.generated.h"

USTRUCT(BlueprintType)
struct FPrompt
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EActionId Input = EActionId::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Prompt;
};
