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
	
	// Time between swapping mesh for the box
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mystery box settings|Spin settings")
	float MysteryBoxSwapTime;
	// Time until weapon swapping should stop (Will be set by getting sound time count)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mystery box settings|Spin settings")
	float MysteryBoxSpinTime;
	// Time for the player to collect box weapon after a spin
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mystery box settings|Spin settings")
	float MysteryBoxDelayTime;
	
	// Timer handles for timers
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mystery box settings|Spin settings")
	FTimerHandle MysteryBoxSwapTimerHandle;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mystery box settings|Spin settings")
	FTimerHandle MysteryBoxSpinTimerHandle;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mystery box settings|Spin settings")
	FTimerHandle MysteryBoxDelayTimerHandle;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mystery box settings|Spin settings")
	USoundBase* MysteryBoxBuildup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mystery box settings|Spin settings")
	USoundBase* ChosenWeaponSound;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void OnConstruction(const FTransform& Transform) override;
	
	UFUNCTION()
	void OpenMysteryBox(class AProjectStriderCharacter* Character);
	UFUNCTION()
	void SwapBoxWeapon();
	UFUNCTION()
	void StopMysteryBox();
	UFUNCTION()
	void OnInteractionWithBoxWeapon(class AProjectStriderCharacter* Character);
	UFUNCTION()
	void OnNonInteractionWithBoxWeapon();
	UFUNCTION()
	void CloseMysteryBox();
};
