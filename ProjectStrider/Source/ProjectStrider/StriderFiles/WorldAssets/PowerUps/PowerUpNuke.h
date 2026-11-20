// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PowerUpBase.h"
#include "PowerUpNuke.generated.h"

UCLASS()
class PROJECTSTRIDER_API APowerUpNuke : public APowerUpBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APowerUpNuke();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	class AProjectStriderGameMode* GameModeREF;
	
	UPROPERTY(EditAnywhere, Category="Power up settings|Nuke settings")
	int NukePointsToAdd;
	
	virtual void ActivetePowerUp(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;
};
