// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PerkBase.h"
#include "PerkDoubleDamage.generated.h"

UCLASS()
class PROJECTSTRIDER_API APerkDoubleDamage : public APerkBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APerkDoubleDamage();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void ActivatePerk(class AProjectStriderCharacter* Character) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Perk Settings|Damage Perk")
	float PerkDamageMultiplier = 1.0f;
};
