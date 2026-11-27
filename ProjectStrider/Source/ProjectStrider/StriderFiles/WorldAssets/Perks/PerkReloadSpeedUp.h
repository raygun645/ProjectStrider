// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PerkBase.h"
#include "PerkReloadSpeedUp.generated.h"

UCLASS()
class PROJECTSTRIDER_API APerkReloadSpeedUp : public APerkBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APerkReloadSpeedUp();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void ActivatePerk(class AProjectStriderCharacter* Character) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Perk Settings|Reload Perk")
	float ReloadSpeedMultiplier = 1.0f;
};
