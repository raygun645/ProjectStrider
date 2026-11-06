// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponWallBuy.generated.h"

UCLASS()
class PROJECTSTRIDER_API AWeaponWallBuy : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AWeaponWallBuy();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UProjectStriderPickUpComponent* PickUpComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* WallBuyMeshComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class USkeletalMeshComponent* WallBuyWeaponComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wall buy settings")
	TSubclassOf<class AProjectStriderWeaponBase> WallBuyWeaponClass;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void OnConstruction(const FTransform& Transform) override;
	
};
