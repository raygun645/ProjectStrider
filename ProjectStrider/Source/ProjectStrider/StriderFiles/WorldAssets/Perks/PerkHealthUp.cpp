// Fill out your copyright notice in the Description page of Project Settings.


#include "PerkHealthUp.h"

#include "ProjectStrider/StriderFiles/Player/ProjectStriderCharacter.h"


// Sets default values
APerkHealthUp::APerkHealthUp()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void APerkHealthUp::BeginPlay()
{
	Super::BeginPlay();
	
}

void APerkHealthUp::ActivatePerk(class AProjectStriderCharacter* Character)
{
	Super::ActivatePerk(Character);
	
	Character->MaxHealth *= HealthMultiplier;
	Character->Health = Character->MaxHealth;
	
	Character->OnHealthUpdate.Broadcast(Character->Health, Character->MaxHealth, false);
	
	UE_LOG(LogTemp, Warning, TEXT("APerkHealthUp::ActivatePerk()"));
}



