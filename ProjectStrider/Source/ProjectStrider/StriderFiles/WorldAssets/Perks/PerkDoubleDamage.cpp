// Fill out your copyright notice in the Description page of Project Settings.


#include "PerkDoubleDamage.h"

#include "ProjectStrider/StriderFiles/Player/ProjectStriderCharacter.h"


// Sets default values
APerkDoubleDamage::APerkDoubleDamage()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void APerkDoubleDamage::BeginPlay()
{
	Super::BeginPlay();
	
}

void APerkDoubleDamage::ActivatePerk(class AProjectStriderCharacter* Character)
{
	Super::ActivatePerk(Character);
	
	// Add it, damage calculation goes from damage * 1 to damage * 2 
	Character->CharacterDamageMultiplier += PerkDamageMultiplier;
	
	UE_LOG(LogTemp, Warning, TEXT("APerkDamageUp::ActivatePerk()"));
	
	// look into how the damage can be accessed from the player and weapon
	// possibly tweak so that the weapon sets its projectiles damage, that way you only need to access the current weapon
}

