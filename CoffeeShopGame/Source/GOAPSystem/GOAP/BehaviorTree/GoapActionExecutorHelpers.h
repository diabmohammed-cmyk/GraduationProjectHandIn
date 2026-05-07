// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BehaviorTreeTypes.h"

class UGoapComponent;
class ACharacter;
class AAIController;
class UGoapActionDataAsset;
class UBehaviorTreeComponent;
struct FGoapActionInstance;
struct FBTExecuteGoapActionMemory;

/**
 * Helper functions for BTTask_ExecuteGoapAction.
 * Breaks up the large task into logical modules for better maintainability.
 */
namespace FGoapActionExecutors
{
	// ===== Action Type Executors =====
	
	EBTNodeResult::Type ExecuteMoveTo(UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action);
	
	EBTNodeResult::Type ExecuteInteract(UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action);
	
	EBTNodeResult::Type ExecuteWait(UGoapComponent* GoapComp, ACharacter* Agent, const FGoapActionInstance& ActionInstance, uint8* NodeMemory);
	
	EBTNodeResult::Type ExecuteWaitForAnimation(UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action);
	
	EBTNodeResult::Type ExecuteInteractAndWaitForNotify(UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, uint8* NodeMemory);
	
	EBTNodeResult::Type ExecuteMoveToAndInteract(UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, uint8* NodeMemory);
	
	EBTNodeResult::Type ExecuteRunBehaviorTree(UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, uint8* NodeMemory);
}

/**
 * Helper functions for GOAP action movement logic.
 */
namespace FGoapMovementHelpers
{
	// Find target actor for movement actions
	AActor* FindTargetActor(UGoapComponent* GoapComp, AActor* Agent, FName TargetKey);
	
	// Check if an action requires movement
	bool IsMovementAction(const UGoapActionDataAsset* Action);
	
	// Check if agent is at action destination
	bool IsAgentAtActionDestination(UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, AActor*& OutTargetActor, float& OutDistanceToTarget);
	
	// Handle when agent has arrived at movement destination
	EBTNodeResult::Type HandleMovementArrived(class UBehaviorTreeComponent& OwnerComp, UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, uint8* NodeMemory, AActor* TargetActor, const TCHAR* Context);
	
	// Handle when agent hasn't reached destination
	EBTNodeResult::Type HandleMovementNotAtDestination(class UBehaviorTreeComponent& OwnerComp, UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, uint8* NodeMemory, float DistanceToTarget, const TCHAR* Context);
	
	// Start or resume a movement request
	EBTNodeResult::Type StartOrResumeMovement(class UBehaviorTreeComponent& OwnerComp, UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, uint8* NodeMemory, const TCHAR* Context, bool bIsRetry);
	
	// Monitor active movement progress
	void MonitorMovementProgress(class UBehaviorTreeComponent& OwnerComp, UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, uint8* NodeMemory, const TCHAR* Context);
}


