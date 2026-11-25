// Fill out your copyright notice in the Description page of Project Settings.


#include "PerkReloadSpeedUp.h"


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

	/*
	 *	Purely pseudocode for now 
	 *	Once reload animations are added, add a variable for reload speed which is used for the in rate for the 
	 *	reload animation, *= that variable by the multiplier to reliably increase the speed of the reload
	 *	
	 */
}


