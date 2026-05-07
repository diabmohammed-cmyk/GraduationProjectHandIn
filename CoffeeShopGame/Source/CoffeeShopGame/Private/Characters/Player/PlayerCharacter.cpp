#include "Characters/Player/PlayerCharacter.h"

#include "Characters/Components/StatHandlerCompatibleCharacterMovementComponent.h"
#include "Systems/Interaction System/Components/InteractionComponent.h"
#include "Components/CapsuleComponent.h"


APlayerCharacter::APlayerCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UStatHandlerCompatibleCharacterMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = false;

	InteractionComponent = CreateDefaultSubobject<UInteractionComponent>(TEXT("InteractionComponent"));
	HolderComponent = CreateDefaultSubobject<UHolderComponent>(TEXT("HolderComponent"));
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	StatHandlableMovementComponent = Cast<UStatHandlerCompatibleCharacterMovementComponent>(GetCharacterMovement());
	GetCapsuleComponent()->OnComponentBeginOverlap.AddDynamic(this, &APlayerCharacter::OnBeginOverlapCounterArea);
	GetCapsuleComponent()->OnComponentEndOverlap.AddDynamic(this, &APlayerCharacter::OnEndOverlapCounterArea);
}

UInteractionComponent* APlayerCharacter::GetInteractionComponent()
{
	return InteractionComponent;
}

UHolderComponent* APlayerCharacter::GetHolderComponent()
{
	return HolderComponent;
}

UStatHandlerCompatibleCharacterMovementComponent* APlayerCharacter::GetStatHandleableCharMoveComp()
{
	return StatHandlableMovementComponent;
}

void APlayerCharacter::OnBeginOverlapCounterArea(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	bInCounterArea = true;
}

void APlayerCharacter::OnEndOverlapCounterArea(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	bInCounterArea = false;
}

