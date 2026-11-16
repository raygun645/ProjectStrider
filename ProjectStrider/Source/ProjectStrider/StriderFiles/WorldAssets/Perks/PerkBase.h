// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PerkBase.generated.h"

UCLASS()
class PROJECTSTRIDER_API APerkBase : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APerkBase();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power up settings")
	class UProjectStriderPickUpComponent* PerkPickUpComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power up settings")
	class UStaticMeshComponent* PerkStaticMeshComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power up settings")
	class UNiagaraSystem* PerkParticleEffects;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power up settings")
	class URotationBounceComponent* RotationBounceComponent;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
};
