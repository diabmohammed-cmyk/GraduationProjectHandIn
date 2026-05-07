// Copyright Epic Games, Inc. All Rights Reserved.

#include "BTTask_CompleteRunBehaviorTreeGoapAction.h"

#include "AIController.h"
#include "GOAPSystem/GOAP/Library/GoapBehaviorTreeActionLibrary.h"

UBTTask_CompleteRunBehaviorTreeGoapAction::UBTTask_CompleteRunBehaviorTreeGoapAction()
{
	NodeName = "GOAP: Complete RunBehaviorTree Action";
}

EBTNodeResult::Type UBTTask_CompleteRunBehaviorTreeGoapAction::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController)
	{
		UE_LOG(LogTemp, Warning, TEXT("BTTask_CompleteRunBehaviorTreeGoapAction: Missing AIController"));
		return EBTNodeResult::Failed;
	}

	AActor* CallbackActor = (CallbackActorSource == EGoapRunBtCallbackActorSource::Controller)
		? Cast<AActor>(AIController)
		: Cast<AActor>(AIController->GetPawn());

	if (!CallbackActor)
	{
		CallbackActor = (CallbackActorSource == EGoapRunBtCallbackActorSource::Controller)
			? Cast<AActor>(AIController->GetPawn())
			: Cast<AActor>(AIController);
	}

	if (!CallbackActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("BTTask_CompleteRunBehaviorTreeGoapAction: No valid callback actor (pawn/controller)"));
		return EBTNodeResult::Failed;
	}

	const bool bSent = UGoapBehaviorTreeActionLibrary::CompleteRunBehaviorTreeGoapAction(CallbackActor, bSuccess);
	return bSent ? EBTNodeResult::Succeeded : EBTNodeResult::Failed;
}


