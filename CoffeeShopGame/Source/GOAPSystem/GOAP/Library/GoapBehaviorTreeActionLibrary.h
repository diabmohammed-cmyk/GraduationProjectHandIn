// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GoapBehaviorTreeActionLibrary.generated.h"

/**
 * Small Blueprint helper nodes for GOAP RunBehaviorTree action completion callbacks.
 */
UCLASS()
class GOAPSYSTEM_API UGoapBehaviorTreeActionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Marks the current GOAP RunBehaviorTree action as complete/failed for the provided actor.
	 * Accepts either the GOAP owner actor, its pawn, or an AIController that owns the pawn.
	 */
	UFUNCTION(BlueprintCallable, Category = "GOAP|BehaviorTree")
	static bool CompleteRunBehaviorTreeGoapAction(AActor* GoapOwnerOrController, bool bSuccess = true);
};

