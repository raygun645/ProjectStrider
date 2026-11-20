// Fill out your copyright notice in the Description page of Project Settings.


#include "PowerUpMaxAmmo.h"

#include "ProjectStrider/StriderFiles/Player/ProjectStriderCharacter.h"
#include "ProjectStrider/StriderFiles/Player/Weapon/ProjectStriderWeaponBase.h"


// Sets default values
APowerUpMaxAmmo::APowerUpMaxAmmo()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void APowerUpMaxAmmo::BeginPlay()
{
	Super::BeginPlay();
	
}

void APowerUpMaxAmmo::ActivetePowerUp(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::ActivetePowerUp(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
	
	// Checking if it is a First Person Character overlapping
	//AProjectStriderCharacter* Character = Cast<AProjectStriderCharacter>(OtherActor);
	if(PlayerREF != nullptr && PlayerREF == OtherActor)
	{
		// set current weapon ammo and reserves to be max (will need changing once player has more than one weapon)
		UE_LOG(LogTemp, Warning, TEXT("APowerUpMaxAmmo::ActivetePowerup"))
		
		if (PlayerREF->CurrentWeapon != nullptr)
		{
			PlayerREF->CurrentWeapon->CurrentAmmo = PlayerREF->CurrentWeapon->MaxAmmo;
			PlayerREF->CurrentWeapon->CurrentAmmoReserves = PlayerREF->CurrentWeapon->MaxAmmoReserves;
			PlayerREF->OnAmmoUpdate.Broadcast(PlayerREF->CurrentWeapon->CurrentAmmo);
			PlayerREF->OnReserveUpdate.Broadcast(PlayerREF->CurrentWeapon->CurrentAmmoReserves);
		}
		
		Destroy();
	}
}


