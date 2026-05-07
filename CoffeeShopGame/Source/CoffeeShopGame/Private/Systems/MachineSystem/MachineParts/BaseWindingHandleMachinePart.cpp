#include "Systems/MachineSystem/MachineParts/BaseWindingHandleMachinePart.h"
#include "Systems/Interaction System/Components/HighlightComponent.h"
#include "Systems/Interaction System/Components/PromptComponent/ActionEnum.h"
#include "Systems/Interaction System/Components/PromptComponent/ItemPromptComponent.h"
#include "Systems/Interaction System/Components/PromptComponent/PromptWidgetBox.h"


//Setup and Tick
ABaseWindingHandleMachinePart::ABaseWindingHandleMachinePart()
{
	PrimaryActorTick.bCanEverTick = true;
}


//hover & interact
void ABaseWindingHandleMachinePart::Local_StartHover_Implementation(FPlayerContext Context)
{
	Super::Local_StartHover_Implementation(Context);
	
	ItemPromptComp->GetPromptBox()->AddPrompts({EAction::MachineInteraction_Turn});
	ItemPromptComp->SetVisibility(true);
}

void ABaseWindingHandleMachinePart::Local_EndHover_Implementation(FPlayerContext Context)
{
	Super::Local_EndHover_Implementation(Context);
	
	if (!ItemPromptComp) return;
	
	ItemPromptComp->SetVisibility(false);
	ItemPromptComp->GetPromptBox()->ClearPrompts();
}

bool ABaseWindingHandleMachinePart::Server_StartInteraction_Implementation(EActionId ActionId, FPlayerContext Context)
{
	Super::Server_StartInteraction_Implementation(ActionId, Context);

	if (ActionId != EActionId::LeftMouseButton) return false;

	if (!Context.MovementComponent) return false;
	Context.MovementComponent->SetMovementMode(MOVE_None);
	
	//For Both
	if (!Context.InteractorController) return false;
	PlayerController = Cast<APlayerController>(Context.InteractorController);
	if (!PlayerController) return false;
	
	//For TickRotateHandleViaCamera
	/*// check if actor is pointing up or left
	RotationPlane = FPlane(GetActorLocation(), GetActorUpVector());*/
	

	//For TickRotateHandleViaMousePos
	PlayerController->SetIgnoreLookInput(true);
	PlayerController->SetShowMouseCursor(true);
	
	FVector2D ViewportSize;
	GEngine->GameViewport->GetViewportSize(ViewportSize);
	InitialMousePosition = ViewportSize / 2;	//center of screen
	
	return true;
}

bool ABaseWindingHandleMachinePart::Server_TickInteraction_Implementation(EActionId ActionId, FPlayerContext Context, float DeltaTime)
{
	TickRotateHandleViaMousePos(DeltaTime);
	
	return Super::Server_TickInteraction_Implementation(ActionId, Context, DeltaTime);
}

float ABaseWindingHandleMachinePart::TickRotateHandleViaCamera(float DeltaTime)
{
	FVector CamOrigin = PlayerController->PlayerCameraManager->GetCameraLocation();
	FVector CamDirection = PlayerController->PlayerCameraManager->GetCameraRotation().Vector();
	FVector HitPoint = FMath::RayPlaneIntersection(CamOrigin, CamDirection, RotationPlane);
	
	FVector Center = GetActorLocation();
	FVector UpVector = GetActorUpVector().GetSafeNormal();
	FVector CurrentDirection = GetActorForwardVector();
	FVector TargetDirection = HitPoint - Center;

	float DeltaAngle = FMath::RadiansToDegrees(FMath::Atan2
		(
			FVector::DotProduct(FVector::CrossProduct(CurrentDirection, TargetDirection), UpVector),
			FVector::DotProduct(CurrentDirection, TargetDirection)
		)
	);

	AddActorWorldRotation(FQuat(UpVector, FMath::DegreesToRadians(DeltaAngle)));

	RotationDelta = FMath::Abs(DeltaAngle);
	return RotationDelta;
}

float ABaseWindingHandleMachinePart::TickRotateHandleViaMousePos(float DeltaTime)
{
	FVector2D CurrentMousePos;
	PlayerController->GetMousePosition(CurrentMousePos.X, CurrentMousePos.Y);

	FVector2D FromCenter = CurrentMousePos - InitialMousePosition;
	
	if (FromCenter.Size() > FromCenterDistance)
	{
		float CurrentAngle = FMath::Atan2(FromCenter.Y, FromCenter.X);
		float DeltaAngle = CurrentAngle - LastAngle;
		
		if (DeltaAngle > PI) DeltaAngle -= 2 * PI;
		if (DeltaAngle < -PI) DeltaAngle += 2 * PI;
		
		RotationDelta = FMath::RadiansToDegrees(DeltaAngle);
		if (MeshComp) MeshComp->AddLocalRotation(FRotator(0, RotationDelta * VisualHandleSpinRate * DeltaTime, 0));

		LastAngle = CurrentAngle;
	}

	return RotationDelta;
}

bool ABaseWindingHandleMachinePart::Server_EndInteraction_Implementation(EActionId ActionId, FPlayerContext Context)
{
	Super::Server_EndInteraction_Implementation(ActionId, Context);

	if (ActionId != EActionId::LeftMouseButton) return false;

	if (!Context.MovementComponent) return false;
	Context.MovementComponent->SetMovementMode(MOVE_Walking);
	
	//For TickRotateHandleViaMousePos
	if (!PlayerController) return false;
	PlayerController->SetIgnoreLookInput(false);
	PlayerController->SetShowMouseCursor(false);
	Client_RestoreGameInput();
	
	//For Both
	PlayerController = nullptr;
	
	RotationDelta = 0;
	
	return true;
}

void ABaseWindingHandleMachinePart::Client_RestoreGameInput_Implementation()
{
	if (!PlayerController) return;

	FInputModeGameOnly InputMode;
	PlayerController->SetInputMode(InputMode);
	FSlateApplication::Get().SetAllUserFocusToGameViewport();
}

float ABaseWindingHandleMachinePart::GetRotationDelta()
{	
	return RotationDelta;
}