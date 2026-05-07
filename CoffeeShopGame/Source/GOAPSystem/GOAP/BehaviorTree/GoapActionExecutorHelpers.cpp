// Copyright Epic Games, Inc. All Rights Reserved.

#include "GoapActionExecutorHelpers.h"
#include "BTTask_ExecuteGoapActionMemory.h"
#include "GOAPSystem/GOAP/Components/GoapComponent.h"
#include "GOAPSystem/GOAP/DataAssets/GoapActionDataAsset.h"
#include "GOAPSystem/AI/Interface/Interractable.h"
#include "BehaviorTree/BehaviorTree.h"
#include "GameFramework/Character.h"
#include "AIController.h"
#include "Kismet/KismetSystemLibrary.h"

// ===== Action Type Executors =====

EBTNodeResult::Type FGoapActionExecutors::ExecuteMoveTo(UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action)
{
	// NOTE: This is now a simple wrapper - the actual logic is in GoapMovementHelpers::StartOrResumeMovement
	// See GoapMovementHelpers.cpp for full implementation
	return EBTNodeResult::Failed;
}

EBTNodeResult::Type FGoapActionExecutors::ExecuteInteract(UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action)
{
	AActor* TargetActor = FGoapMovementHelpers::FindTargetActor(GoapComp, Agent, Action->TargetActorKey);
	if (!TargetActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("ExecuteInteract: No actor found for interaction key '%s'"), *Action->TargetActorKey.ToString());
	    GoapComp->FailCurrentAction();
	    return EBTNodeResult::Failed;
	}

	if (UKismetSystemLibrary::DoesImplementInterface(TargetActor, UGOAPInteractable::StaticClass()))
	{
		IGOAPInteractable::Execute_Interact(TargetActor, Agent);
	}
	
	if (Action->AnimationMontage && Agent->GetMesh())
	{
		UAnimInstance* AnimInstance = Agent->GetMesh()->GetAnimInstance();
		if (AnimInstance)
		{
	    	AnimInstance->Montage_Play(Action->AnimationMontage);
	    	return EBTNodeResult::InProgress;
		}
		UE_LOG(LogTemp, Warning, TEXT("ExecuteInteract: No animation instance; completing without montage for action '%s'"),
			*Action->ActionName.ToString());
	}
	
	GoapComp->CompleteCurrentAction();
	return EBTNodeResult::Succeeded;
}

EBTNodeResult::Type FGoapActionExecutors::ExecuteWait(UGoapComponent* GoapComp, ACharacter* Agent, const FGoapActionInstance& ActionInstance, uint8* NodeMemory)
{
	if (!GoapComp || !Agent || !ActionInstance.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("ExecuteWait: Invalid input"));
		if (GoapComp) GoapComp->FailCurrentAction();
		return EBTNodeResult::Failed;
	}
	
	UGoapActionDataAsset* Action = ActionInstance.SourceDataAsset;
	FBTExecuteGoapActionMemory* Memory = (FBTExecuteGoapActionMemory*)NodeMemory;
	
	if (Memory)
	{
		Memory->WaitTimeRemaining = ActionInstance.RuntimeDuration;
		Memory->bIsWaiting = true;
		Memory->bWaitingForInteraction = (Action->WaitType == EGoapWaitType::Interaction || 
										  Action->WaitType == EGoapWaitType::TimeOrInteraction);
		Memory->bInteractionReceived = false;
		
		// Optionally play an animation during the wait
		if (Action->AnimationMontage && Agent->GetMesh())
		{
			if (UAnimInstance* AnimInstance = Agent->GetMesh()->GetAnimInstance())
			{
				AnimInstance->Montage_Play(Action->AnimationMontage);
			}
		}
	}
	return EBTNodeResult::InProgress;
}

EBTNodeResult::Type FGoapActionExecutors::ExecuteWaitForAnimation(UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action)
{
	if (!GoapComp || !Agent || !Action)
	{
		UE_LOG(LogTemp, Error, TEXT("ExecuteWaitForAnimation: Invalid input"));
		if (GoapComp) GoapComp->FailCurrentAction();
		return EBTNodeResult::Failed;
	}
	
	if (!Action->AnimationMontage)
	{
		UE_LOG(LogTemp, Warning, TEXT("ExecuteWaitForAnimation: No animation montage for action '%s'"), *Action->ActionName.ToString());
		GoapComp->FailCurrentAction();
		return EBTNodeResult::Failed;
	}
	
	USkeletalMeshComponent* Mesh = Agent->GetMesh();
	if (!Mesh)
	{
		UE_LOG(LogTemp, Warning, TEXT("ExecuteWaitForAnimation: Agent has no mesh"));
		GoapComp->FailCurrentAction();
		return EBTNodeResult::Failed;
	}
	
	UAnimInstance* AnimInstance = Mesh->GetAnimInstance();
	if (!AnimInstance)
	{
		UE_LOG(LogTemp, Warning, TEXT("ExecuteWaitForAnimation: No animation instance"));
		GoapComp->FailCurrentAction();
		return EBTNodeResult::Failed;
	}
	
	float MontageLength = AnimInstance->Montage_Play(Action->AnimationMontage);
	if (MontageLength <= 0.0f)
	{
		UE_LOG(LogTemp, Warning, TEXT("ExecuteWaitForAnimation: Failed to play montage '%s'"), *Action->AnimationMontage->GetName());
		GoapComp->FailCurrentAction();
		return EBTNodeResult::Failed;
	}
	
	return EBTNodeResult::InProgress;
}

EBTNodeResult::Type FGoapActionExecutors::ExecuteInteractAndWaitForNotify(UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, uint8* NodeMemory)
{
	// NOTE: This function is complex with movement. Full implementation is in GoapMovementHelpers.cpp
	return EBTNodeResult::Failed;
}

EBTNodeResult::Type FGoapActionExecutors::ExecuteMoveToAndInteract(UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, uint8* NodeMemory)
{
	// NOTE: This function combines movement + interaction. Full implementation is in GoapMovementHelpers.cpp
	return EBTNodeResult::Failed;
}

EBTNodeResult::Type FGoapActionExecutors::ExecuteRunBehaviorTree(UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, uint8* NodeMemory)
{
	if (!GoapComp || !Agent || !Action)
	{
		if (GoapComp) GoapComp->FailCurrentAction();
		return EBTNodeResult::Failed;
	}

	if (!Action->BehaviorTreeToRun)
	{
		UE_LOG(LogTemp, Warning, TEXT("ExecuteRunBehaviorTree: No behavior tree assigned for action '%s'"), *Action->ActionName.ToString());
		GoapComp->FailCurrentAction();
		return EBTNodeResult::Failed;
	}

	AAIController* AIController = Cast<AAIController>(Agent->GetController());
	if (!AIController)
	{
		UE_LOG(LogTemp, Warning, TEXT("ExecuteRunBehaviorTree: Agent has no AIController for action '%s'"), *Action->ActionName.ToString());
		GoapComp->FailCurrentAction();
		return EBTNodeResult::Failed;
	}

	FBTExecuteGoapActionMemory* Memory = (FBTExecuteGoapActionMemory*)NodeMemory;
	if (Memory)
	{
		Memory->bWaitingForBehaviorTreeCompletion = true;
		Memory->bBehaviorTreeCompleted = false;
		Memory->bBehaviorTreeSucceeded = false;
	}

	if (!AIController->RunBehaviorTree(Action->BehaviorTreeToRun))
	{
		UE_LOG(LogTemp, Warning, TEXT("ExecuteRunBehaviorTree: Failed to run behavior tree '%s'"), *Action->BehaviorTreeToRun->GetName());
		GoapComp->FailCurrentAction();
		return EBTNodeResult::Failed;
	}

	UE_LOG(LogTemp, Log, TEXT("ExecuteRunBehaviorTree: Started tree '%s'; waiting for completion"), *Action->BehaviorTreeToRun->GetName());
	return EBTNodeResult::InProgress;
}


