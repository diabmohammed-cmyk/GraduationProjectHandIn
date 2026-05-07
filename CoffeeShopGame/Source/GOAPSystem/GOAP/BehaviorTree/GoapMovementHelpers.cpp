// Copyright Epic Games, Inc. All Rights Reserved.

#include "GoapActionExecutorHelpers.h"
#include "BTTask_ExecuteGoapAction.h"
#include "BTTask_ExecuteGoapActionMemory.h"
#include "GOAPSystem/GOAP/Components/GoapComponent.h"
#include "GOAPSystem/GOAP/DataAssets/GoapActionDataAsset.h"
#include "GOAPSystem/AI/Interface/Interractable.h"
#include "../Subsystems/GoapWorldSubsystem.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetSystemLibrary.h"

// ===== Movement Helper Implementations =====

AActor* FGoapMovementHelpers::FindTargetActor(UGoapComponent* GoapComp, AActor* Agent, FName TargetKey)
{
	if (!GoapComp || !Agent || TargetKey.IsNone())
		return nullptr;

	// First try to get from world state
	AActor* TargetActor = GoapComp->GetWorldState().GetActorState(TargetKey);
	
	// Fall back to tag-based lookup via subsystem
	if (!TargetActor)
	{
		if (UWorld* World = Agent->GetWorld())
		{
			if (UGoapWorldSubsystem* GoapWorldSubsystem = World->GetSubsystem<UGoapWorldSubsystem>())
			{
				TargetActor = GoapWorldSubsystem->GetActorByKeyOrTag(Agent, TargetKey);
			}
		}
	}
	
	return TargetActor;
}

bool FGoapMovementHelpers::IsMovementAction(const UGoapActionDataAsset* Action)
{
	return Action &&
		(Action->InteractionType == EGoapInteractionType::MoveTo ||
		 Action->InteractionType == EGoapInteractionType::MoveToAndInteract ||
		 (Action->InteractionType == EGoapInteractionType::InteractAndWaitForNotify && Action->bMoveToTargetBeforeInteractNotify));
}

bool FGoapMovementHelpers::IsAgentAtActionDestination(UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, AActor*& OutTargetActor, float& OutDistanceToTarget)
{
	OutTargetActor = FindTargetActor(GoapComp, Agent, Action ? Action->TargetActorKey : NAME_None);
	OutDistanceToTarget = TNumericLimits<float>::Max();

	if (!OutTargetActor || !Agent || !Action)
		return false;

	const FVector AgentLocation = Agent->GetActorLocation();
	const FVector TargetLocation = OutTargetActor->GetActorLocation();

	FVector BoundsOrigin = FVector::ZeroVector;
	FVector BoundsExtent = FVector::ZeroVector;
	OutTargetActor->GetActorBounds(true, BoundsOrigin, BoundsExtent);

	const float DistanceToTargetCenter = FVector::Dist2D(AgentLocation, TargetLocation);
	const float BoundsRadius = FVector2D(BoundsExtent.X, BoundsExtent.Y).Size();
	if (BoundsRadius > KINDA_SMALL_NUMBER)
	{
		OutDistanceToTarget = FMath::Max(0.0f, DistanceToTargetCenter - BoundsRadius);
	}
	else
	{
		OutDistanceToTarget = DistanceToTargetCenter;
	}

	return OutDistanceToTarget <= Action->AcceptanceRadius;
}

EBTNodeResult::Type FGoapMovementHelpers::HandleMovementArrived(UBehaviorTreeComponent& OwnerComp, UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, uint8* NodeMemory, AActor* TargetActor, const TCHAR* Context)
{
	FBTExecuteGoapActionMemory* Memory = (FBTExecuteGoapActionMemory*)NodeMemory;
	if (Memory)
	{
		Memory->bMoveRequestActive = false;
	}

	if (!GoapComp || !Agent || !Action)
	{
		if (GoapComp) GoapComp->FailCurrentAction();
		return EBTNodeResult::Failed;
	}

	switch (Action->InteractionType)
	{
	case EGoapInteractionType::MoveTo:
		UE_LOG(LogTemp, Log, TEXT("%s: Destination verified - completing MoveTo"), Context);
		GoapComp->CompleteCurrentAction();
		return EBTNodeResult::Succeeded;

	case EGoapInteractionType::MoveToAndInteract:
		if (!TargetActor)
		{
			UE_LOG(LogTemp, Warning, TEXT("%s: MoveToAndInteract target is invalid"), Context);
			GoapComp->FailCurrentAction();
			return EBTNodeResult::Failed;
		}

		if (UKismetSystemLibrary::DoesImplementInterface(TargetActor, UGOAPInteractable::StaticClass()))
		{
			IGOAPInteractable::Execute_Interact(TargetActor, Agent);
		}

		if (Action->AnimationMontage && Agent->GetMesh())
		{
			if (UAnimInstance* AnimInstance = Agent->GetMesh()->GetAnimInstance())
			{
				const float MontageLength = AnimInstance->Montage_Play(Action->AnimationMontage);
				if (MontageLength > 0.0f)
				{
					if (Memory) Memory->bMovementCompleted = true;
					return EBTNodeResult::InProgress;
				}
			}
		}

		GoapComp->CompleteCurrentAction();
		return EBTNodeResult::Succeeded;

	case EGoapInteractionType::InteractAndWaitForNotify:
		if (!Action->bMoveToTargetBeforeInteractNotify)
		{
			GoapComp->CompleteCurrentAction();
			return EBTNodeResult::Succeeded;
		}

		if (!TargetActor)
		{
			UE_LOG(LogTemp, Warning, TEXT("%s: InteractAndWaitForNotify target invalid"), Context);
			GoapComp->FailCurrentAction();
			return EBTNodeResult::Failed;
		}

		if (UKismetSystemLibrary::DoesImplementInterface(TargetActor, UGOAPInteractable::StaticClass()))
		{
			IGOAPInteractable::Execute_Interact(TargetActor, Agent);
		}

		if (Action->AnimationMontage && Agent->GetMesh())
		{
			if (UAnimInstance* AnimInstance = Agent->GetMesh()->GetAnimInstance())
			{
				AnimInstance->Montage_Play(Action->AnimationMontage);
			}
		}

		if (Memory)
		{
			Memory->bWaitingForNotify = true;
			Memory->bInteractionReceived = false;
		}

		return EBTNodeResult::InProgress;

	default:
		GoapComp->CompleteCurrentAction();
		return EBTNodeResult::Succeeded;
	}
}

EBTNodeResult::Type FGoapMovementHelpers::HandleMovementNotAtDestination(UBehaviorTreeComponent& OwnerComp, UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, uint8* NodeMemory, float DistanceToTarget, const TCHAR* Context)
{
	// NOTE: Full retry logic implementation delegated to BTTask_ExecuteGoapAction
	// This would contain path retry logic if movement failed
	return EBTNodeResult::Failed;
}

EBTNodeResult::Type FGoapMovementHelpers::StartOrResumeMovement(UBehaviorTreeComponent& OwnerComp, UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, uint8* NodeMemory, const TCHAR* Context, bool bIsRetry)
{
	// NOTE: Full movement initiation logic is in BTTask_ExecuteGoapAction::StartOrResumeMovement
	// This delegates to that for now
	return EBTNodeResult::Failed;
}

void FGoapMovementHelpers::MonitorMovementProgress(UBehaviorTreeComponent& OwnerComp, UGoapComponent* GoapComp, ACharacter* Agent, UGoapActionDataAsset* Action, uint8* NodeMemory, const TCHAR* Context)
{
	// NOTE: Full monitoring logic is in BTTask_ExecuteGoapAction::MonitorMovementProgress
	// This just marks the dependency
}

