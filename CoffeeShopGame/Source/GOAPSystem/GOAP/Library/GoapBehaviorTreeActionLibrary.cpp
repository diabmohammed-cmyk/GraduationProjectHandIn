// Copyright Epic Games, Inc. All Rights Reserved.

#include "GoapBehaviorTreeActionLibrary.h"

#include "AIController.h"
#include "GameFramework/Pawn.h"
#include "GOAPSystem/AI/Utils/AIComponentUtils.h"
#include "GOAPSystem/GOAP/Components/GoapComponent.h"

bool UGoapBehaviorTreeActionLibrary::CompleteRunBehaviorTreeGoapAction(AActor* GoapOwnerOrController, bool bSuccess)
{
	if (!GoapOwnerOrController)
	{
		UE_LOG(LogTemp, Warning, TEXT("GOAP BT Helper: Invalid actor passed to CompleteRunBehaviorTreeGoapAction"));
		return false;
	}

	AActor* ResolvedOwner = GoapOwnerOrController;
	if (const AAIController* AIController = Cast<AAIController>(GoapOwnerOrController))
	{
		if (APawn* ControlledPawn = AIController->GetPawn())
		{
			ResolvedOwner = ControlledPawn;
		}
	}

	UGoapComponent* GoapComp = FAIComponentUtils::GetGoapComponent(ResolvedOwner);
	if (!GoapComp)
	{
		UE_LOG(LogTemp, Warning, TEXT("GOAP BT Helper: No GoapComponent found on '%s'"), *ResolvedOwner->GetName());
		return false;
	}

	GoapComp->NotifyBehaviorTreeActionCompleted(bSuccess);
	return true;
}

