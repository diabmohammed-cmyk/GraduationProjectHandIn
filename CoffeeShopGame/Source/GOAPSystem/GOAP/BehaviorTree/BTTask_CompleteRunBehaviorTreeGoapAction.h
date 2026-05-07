// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_CompleteRunBehaviorTreeGoapAction.generated.h"

UENUM(BlueprintType)
enum class EGoapRunBtCallbackActorSource : uint8
{
	Pawn UMETA(DisplayName = "Pawn"),
	Controller UMETA(DisplayName = "Controller")
};

/**
 * Ends a GOAP RunBehaviorTree action by sending the explicit completion callback.
 */
UCLASS(meta = (DisplayName = "GOAP: Complete RunBehaviorTree Action", Keywords = "GOAP RunBehaviorTree Complete Callback"))
class GOAPSYSTEM_API UBTTask_CompleteRunBehaviorTreeGoapAction : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_CompleteRunBehaviorTreeGoapAction();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	/** Which actor reference is used when sending the GOAP completion callback. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GOAP")
	EGoapRunBtCallbackActorSource CallbackActorSource = EGoapRunBtCallbackActorSource::Controller;

	/** True completes GOAP action successfully; false fails it. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GOAP")
	bool bSuccess = true;
};

