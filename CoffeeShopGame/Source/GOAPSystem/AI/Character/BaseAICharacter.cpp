// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseAICharacter.h"


// Sets default values
ABaseAICharacter::ABaseAICharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	ActivatableComp = CreateDefaultSubobject<UActivatableComponent>("ActivatableComponent");
	GoapComp = CreateDefaultSubobject<UGoapComponent>("GOAP");
	DebugComp = CreateDefaultSubobject<UAIDebugComponent>("DebugComponent");
}


void ABaseAICharacter::OnPoolSpawned_Implementation(FVector Location, FRotator Rotation)
{
	
}

void ABaseAICharacter::OnPoolReturned_Implementation()
{
	if (GoapComp)
	{
		GoapComp->ResetExecutionState();
	}
}
