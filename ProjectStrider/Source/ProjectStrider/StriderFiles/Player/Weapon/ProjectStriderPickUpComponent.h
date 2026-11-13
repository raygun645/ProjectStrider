// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/SphereComponent.h"
#include "ProjectStrider/StriderFiles/Player/ProjectStriderCharacter.h"
#include "ProjectStriderPickUpComponent.generated.h"

// Declaration of the delegate that will be called when someone picks this up
// The character picking this up is the parameter sent with the notification
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPickUp, AProjectStriderCharacter*, PickUpCharacter);

UCLASS(Blueprintable, BlueprintType, ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PROJECTSTRIDER_API UProjectStriderPickUpComponent : public USphereComponent
{
	GENERATED_BODY()

public:
	
	UPROPERTY(EditAnywhere)
	int PickupCost;
	
	UPROPERTY(EditAnywhere)
	bool IsPerk;
	
	UPROPERTY(EditAnywhere)
	bool IsPowerUp;
	
	/** Delegate to whom anyone can subscribe to receive this event */
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnPickUp OnPickUp;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* PickUpSound;
	
	void DoInteract(AProjectStriderCharacter* Character);
	
	void ActivatePowerUp();

	UProjectStriderPickUpComponent();
protected:
	
	class AProjectStriderGameMode* GameMode;

	/** Called when the game starts */
	virtual void BeginPlay() override;

	/** Code for when something overlaps this component */
	UFUNCTION()
	void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};