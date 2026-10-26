// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProjectStriderWeaponBase.generated.h"

class AProjectStriderCharacter;

UCLASS()
class PROJECTSTRIDER_API AProjectStriderWeaponBase : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AProjectStriderWeaponBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(EditAnywhere)
	class USkeletalMeshComponent* WeaponMeshComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UProjectStriderPickUpComponent* PickUpComponent;
	
	UPROPERTY(EditAnywhere)
	class USceneComponent* MuzzleComponent;
	
public:
	/** Projectile class to spawn */
	UPROPERTY(EditDefaultsOnly, Category=Projectile)
	TSubclassOf<class AProjectStriderProjectile> ProjectileClass;

	/** Sound to play each time we fire */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Gameplay)
	USoundBase* FireSound;
	
	/** Player skeleton montage when firing */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	UAnimMontage* PlayerFireAnimation;
	
	/** Weapon skeleton montage when firing */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	UAnimMontage* WeaponFireAnimation;

	/** Gun muzzle's offset from the characters location */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Gameplay)
	FVector MuzzleOffset;

	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	class UInputMappingContext* WeaponMappingContext;

	/** Fire Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	class UInputAction* FireAction;

	/** Attaches the actor to a FirstPersonCharacter */
	UFUNCTION(BlueprintCallable, Category="Weapon")
	bool AttachWeapon(AProjectStriderCharacter* TargetCharacter);

	/** Make the weapon Fire a Projectile */
	UFUNCTION(BlueprintCallable, Category="Weapon")
	void Fire();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shooting effects")
	class UNiagaraSystem* GunshotSystem;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shooting effects")
	FRotator RotationOffset;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int CurrentAmmo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int MaxAmmo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int CurrentAmmoReserves;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int MaxAmmoReserves;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	class UInputAction* ReloadAction;
	
	UFUNCTION()
	void Reload();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Gameplay)
	USoundBase* ReloadSound;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Gameplay)
	USoundBase* NoAmmoSound;

protected:
	/** Ends gameplay for this component. */
	UFUNCTION()
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	/** The Character holding this weapon*/
	AProjectStriderCharacter* Character;
	
	FVector GetWeaponTargetLocation();
	FTransform CalculateProjectileTransform(const FVector& TargetLocation) const;
};
