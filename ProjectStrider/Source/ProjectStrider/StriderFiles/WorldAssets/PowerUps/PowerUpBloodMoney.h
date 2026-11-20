// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PowerUpBase.h"
#include "PowerUpBloodMoney.generated.h"

UCLASS()
class PROJECTSTRIDER_API APowerUpBloodMoney : public APowerUpBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APowerUpBloodMoney();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	class AProjectStriderGameMode* GameModeREF;
	
	UPROPERTY(EditAnywhere, Category="Power up settings|BloodMoney settings")
	int BloodMoneyToAdd;
	
	virtual void ActivetePowerUp(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;
};
