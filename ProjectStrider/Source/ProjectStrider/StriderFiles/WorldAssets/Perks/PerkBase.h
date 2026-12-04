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
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Perk settings")
	class UProjectStriderPickUpComponent* PerkPickUpComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Perk settings")
	class UStaticMeshComponent* PerkMachineStaticMeshComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Perk settings")
	class UStaticMeshComponent* PerkMachineSignStaticMeshComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Perk settings")
	class UNiagaraComponent* PerkParticleEffects;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Perk settings")
	UAudioComponent* PerkJingleSoundComponent;
	
	// settings to be overwritten
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Perk settings")
	FString PerkName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Perk settings")
	UTexture2D* PerkIcon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Perk settings")
	FColor PerkColor;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UFUNCTION()
	virtual void ActivatePerk(class AProjectStriderCharacter* Character);
	
	// this one stops the player from collecting the same perk twice 
	UFUNCTION()
	void OnPerkCollection();
};
