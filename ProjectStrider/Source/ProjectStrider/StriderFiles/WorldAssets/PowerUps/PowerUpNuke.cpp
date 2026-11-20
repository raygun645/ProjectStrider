// Fill out your copyright notice in the Description page of Project Settings.


#include "PowerUpNuke.h"

#include "Kismet/GameplayStatics.h"
#include "ProjectStrider/StriderFiles/GameFiles/ProjectStriderGameMode.h"
#include "ProjectStrider/StriderFiles/Player/ProjectStriderCharacter.h"


// Sets default values
APowerUpNuke::APowerUpNuke()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void APowerUpNuke::BeginPlay()
{
	Super::BeginPlay();
	
	GameModeREF = Cast<AProjectStriderGameMode>(GetWorld()->GetAuthGameMode());
	
}

void APowerUpNuke::ActivetePowerUp(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::ActivetePowerUp(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
	
	// Checking if it is a First Person Character overlapping
	AProjectStriderCharacter* Character = Cast<AProjectStriderCharacter>(OtherActor);
	if(Character != nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("APowerUpNuke::ActivetePowerup"))
		
		GameModeREF->PU_NukeEnemies(NukePointsToAdd);
		
		// play power up sound if one is set
		if (PowerUpSound != nullptr)
		{
			UGameplayStatics::PlaySoundAtLocation(this, PowerUpSound, GetActorLocation());
		}
		
		Destroy();
	}
}

