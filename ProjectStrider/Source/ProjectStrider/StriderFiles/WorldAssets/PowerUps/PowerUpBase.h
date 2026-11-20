// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PowerUpBase.generated.h"

UCLASS()
class PROJECTSTRIDER_API APowerUpBase : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APowerUpBase();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power up settings")
	class UProjectStriderPickUpComponent* PowerUpPickUpComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power up settings")
	class UStaticMeshComponent* PowerUpStaticMeshComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power up settings")
	class UNiagaraComponent* PowerUpParticleEffects;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power up settings")
	class URotationBounceComponent* RotationBounceComponent;
	
	// stuff thats generally shared amoungst each powerup, still needs to be set in each child
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power up settings")
	USoundBase* PowerUpAppearSound;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power up settings")
	UAudioComponent* PowerUpWaitLoopSoundComp;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power up settings")
	float PowerUpIdleTime = 20.0f;
	
	FTimerHandle PowerUpIdleTimerHandle;
	void DestroyPowerUp();
	
	// overriden by children for name and icon
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power up settings")
	FString PowerUpName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power up settings")
	UTexture2D* PowerUpIcon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power up settings")
	USoundBase* PowerUpSound;
	
	// maybe a point light but that can come after 

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UFUNCTION()
	virtual void ActivetePowerUp(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, 
		const FHitResult & SweepResult);
	
	class AProjectStriderCharacter* PlayerREF;
};
