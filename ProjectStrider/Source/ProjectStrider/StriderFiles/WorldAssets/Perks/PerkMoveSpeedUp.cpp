// Fill out your copyright notice in the Description page of Project Settings.


#include "PerkMoveSpeedUp.h"

#include "../../../../../../../../../../../../Program Files/Epic Games/UE_5.5/Engine/Source/Runtime/Engine/Classes/GameFramework/CharacterMovementComponent.h"
#include "../../Player/ProjectStriderCharacter.h"


// Sets default values
APerkMoveSpeedUp::APerkMoveSpeedUp()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void APerkMoveSpeedUp::BeginPlay()
{
	Super::BeginPlay();
	
}

void APerkMoveSpeedUp::ActivatePerk(class AProjectStriderCharacter* Character)
{
	Super::ActivatePerk(Character);
	
	// multiply current move speed by multiplier
	Character->GetCharacterMovement()->MaxWalkSpeed *= PerkMoveSpeedMultiplier;
	
	UE_LOG(LogTemp, Warning, TEXT("APerkSpeedUp::ActivatePerk()"));
}

