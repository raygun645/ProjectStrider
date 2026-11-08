// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponMysteryBox.generated.h"

UCLASS()
class PROJECTSTRIDER_API AWeaponMysteryBox : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AWeaponMysteryBox();

	// interaction component for box and chosen weapon
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UProjectStriderPickUpComponent* MysteryBoxInteractionComponent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UProjectStriderPickUpComponent* ChosenWeaponInteractionComponent;
	
	// meshes comps for box and lid
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* MysteryBoxMeshComponent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* MysteryBoxLidMeshComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class USkeletalMeshComponent* BoxWeaponComponent;
	
	// weapons to choose from and variable for chosen class
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mystery box settings")
	TSubclassOf<class AProjectStriderWeaponBase> ChosenBoxWeaponClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mystery box settings")
	TArray<TSubclassOf<AProjectStriderWeaponBase>> MysteryBoxWeaponClasses;
	
	
	// variables for spin time and time delay before closing (with timer handles)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mystery box settings|Spin time")
	float MysteryBoxSpinTime;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mystery box settings|Spin time")
	float MysteryBoxDelayTime;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mystery box settings | Spin time")
	FTimerHandle MysteryBoxTimerHandle;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mystery box settings | Spin time")
	FTimerHandle MysteryBoxDelayTimerHandle;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void OnConstruction(const FTransform& Transform) override;
	
	UFUNCTION()
	void OnInteractWithBox(class AProjectStriderCharacter* Character);
};
