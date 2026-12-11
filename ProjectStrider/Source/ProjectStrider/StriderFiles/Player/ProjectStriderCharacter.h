// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "ProjectStriderCharacter.generated.h"

class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOverlapUIUpdate, FString, NewOverlapText);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnHealthUpdate, float, CurrHealth, float, MaxHealth, bool, IsDamage);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCurrentAmmoUpdate, int, NewAmmoCount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAmmoReservesUpdate, int, NewReserveCount);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPowerUpCollected, FString, PowerUpName, UTexture2D*, PowerUpIcon);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnPerkCollected, FString, PerkName, UTexture2D*, PerkIcon, FColor, PerkColor);

UCLASS(config=Game)
class AProjectStriderCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Pawn mesh: 1st person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Mesh, meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* Mesh1P;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* LookAction;
	
	/** Interact Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* InteractAction;
	
public:
	AProjectStriderCharacter();

protected:
	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

protected:
	// APawn interface
	virtual void NotifyControllerChanged() override;
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
	// End of APawn interface
	
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlay) override;

public:
	/** Returns Mesh1P subobject **/
	USkeletalMeshComponent* GetMesh1P() const { return Mesh1P; }
	/** Returns FirstPersonCameraComponent subobject **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }
	
	float Health = 100;
	float MaxHealth = 100;

	UFUNCTION(BlueprintCallable)
	void ModifyHealth(float ModifiedHealth);
	
	UPROPERTY(BlueprintAssignable)
	FOnHealthUpdate OnHealthUpdate;
	
	class APlayerController* PlayerCon;
	
	class AProjectStriderGameMode* GameMode;
	
	class UProjectStriderPickUpComponent* PickUpComponent;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<class UUserWidget> PlayerHUDClass;
	
	UPROPERTY()
	class UUserWidget* PlayerHUD;
	
	UPROPERTY(EditAnywhere)
	class UCapsuleComponent* PlayerCollision;
	
	UFUNCTION()
	void OnPlayerOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnPlayerOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	UPROPERTY(BlueprintAssignable)
	FOnOverlapUIUpdate OnOverlapUIUpdate;
	
	// purely used by weapon for UI updates
	UPROPERTY(BlueprintAssignable)
	FOnCurrentAmmoUpdate OnAmmoUpdate;
	UPROPERTY(BlueprintAssignable)
	FOnAmmoReservesUpdate OnReserveUpdate;
	
	UFUNCTION()
	void Interact();
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<class UGameOverWidget> GameOverWidgetClass;
	
	UPROPERTY()
	class UGameOverWidget* GameOverWidget;
	
	UPROPERTY(BlueprintReadWrite)
	class AProjectStriderWeaponBase* CurrentWeapon;
	
	UFUNCTION(BlueprintCallable)
	void UpdateWeaponData();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Settings|Perk Variables")
	float CharacterDamageMultiplier = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Settings|Perk Variables")
	float CharacterReloadMultiplier = 1.0f;
	
	// delegates for power-ups and perks
	UPROPERTY(BlueprintAssignable)
	FOnPerkCollected OnPerkCollected;
	UPROPERTY(BlueprintAssignable)
	FOnPowerUpCollected OnPowerUpCollected;
};

