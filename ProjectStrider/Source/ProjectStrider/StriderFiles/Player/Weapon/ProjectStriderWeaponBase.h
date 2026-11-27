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
	
	USkeletalMeshComponent* GetWeaponMesh() const { return WeaponMeshComponent;} // for wall buy
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UProjectStriderPickUpComponent* PickUpComponent;
	
	UPROPERTY(EditAnywhere)
	class USceneComponent* MuzzleComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class URotationBounceComponent* RotationBounceComponent;
	
public:
	/** Projectile class to spawn */
	UPROPERTY(EditDefaultsOnly, Category = "Common Settings")
	TSubclassOf<class AProjectStriderProjectile> ProjectileClass;

	/** Sound to play each time we fire */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Common Settings")
	USoundBase* FireSound;
	
	/** Player skeleton montage when firing */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Common Settings")
	UAnimMontage* PlayerFireAnimation;
	
	/** Weapon skeleton montage when firing */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Common Settings")
	UAnimMontage* WeaponFireAnimation;

	/** Gun muzzle's offset from the characters location */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Common Settings")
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
	void StartFire();
	UFUNCTION(BlueprintCallable, Category="Weapon")
	void StopFire();
	
	UFUNCTION(BlueprintCallable, Category="Weapon")
	void SemiAutoFire();
	UFUNCTION(BlueprintCallable, Category="Weapon")
	void FullAutoFire();
	UFUNCTION(BlueprintCallable, Category="Weapon")
	void BoltOrPumpFire();
	
	UFUNCTION(BlueprintCallable, Category="Weapon")
	void FireProjectile();
	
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
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Common Settings")
	UAnimMontage* WeaponReloadAnimation;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shooting effects")
	USoundBase* ReloadSound;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shooting effects")
	USoundBase* NoAmmoSound;
	
	// Fire mode settings TODO: Make this a enum
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Common Settings")
	bool IsAutomatic;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Common Settings")
	bool IsSemiAutomatic;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Common Settings")
	bool IsBoltOrPumpAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Common Settings")
	bool CanShoot;
	
	// delay between shots, will be set manually or to be the length of the shoot anim
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Common Settings")
	float ShotDelay;
	
	// timer for shot delay
	UPROPERTY()
	FTimerHandle ShotDelayTimerHandle;
	void SetCanShoot();
	
	// sound for delay, ie shotgun rack or rifle bolt
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Common Settings")
	USoundBase* DelaySound;
	
	UPROPERTY()
	FTimerHandle FullAutoTimerHandle;
	UPROPERTY(editAnywhere, BlueprintReadWrite, Category = "Common Settings")
	float FireRate;
	
	UPROPERTY(editAnywhere, BlueprintReadWrite, Category = "Common Settings")
	float WeaponDamage;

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
