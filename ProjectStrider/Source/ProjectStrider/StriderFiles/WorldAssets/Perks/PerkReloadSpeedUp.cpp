// Fill out your copyright notice in the Description page of Project Settings.


#include "PerkReloadSpeedUp.h"

#include "ProjectStrider/StriderFiles/Player/ProjectStriderCharacter.h"


// Sets default values
APerkReloadSpeedUp::APerkReloadSpeedUp()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void APerkReloadSpeedUp::BeginPlay()
{
	Super::BeginPlay();
	
}

void APerkReloadSpeedUp::ActivatePerk(class AProjectStriderCharacter* Character)
{
	Super::ActivatePerk(Character);
	
	// Add it, reload rate calculation goes from damage * 1 to damage * 2
	Character->CharacterReloadMultiplier += ReloadSpeedMultiplier;

	UE_LOG(LogTemp, Warning, TEXT("APerkReloadUp::ActivatePerk()"));
	// only works with the test anim for now until more animations are added
}


