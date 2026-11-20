// Fill out your copyright notice in the Description page of Project Settings.


#include "PowerUpBloodMoney.h"

#include "ProjectStrider/StriderFiles/GameFiles/ProjectStriderGameMode.h"
#include "ProjectStrider/StriderFiles/Player/ProjectStriderCharacter.h"


// Sets default values
APowerUpBloodMoney::APowerUpBloodMoney()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void APowerUpBloodMoney::BeginPlay()
{
	Super::BeginPlay();
	
	GameModeREF = Cast<AProjectStriderGameMode>(GetWorld()->GetAuthGameMode());
	
}

void APowerUpBloodMoney::ActivetePowerUp(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::ActivetePowerUp(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
	
	// Checking if it is a First Person Character overlapping
	//AProjectStriderCharacter* Character = Cast<AProjectStriderCharacter>(OtherActor);
	if(PlayerREF != nullptr && PlayerREF == OtherActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("APowerUpBloodMoney::ActivetePowerup"))
		
		GameModeREF->PU_BloodMoney(BloodMoneyToAdd);
		Destroy();
	}
}

