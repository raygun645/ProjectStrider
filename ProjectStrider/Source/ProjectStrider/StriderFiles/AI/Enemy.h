// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Runtime/Engine/Classes/GameFramework/Character.h"
#include "Enemy.generated.h"

struct FAIRequestID;

UCLASS()
class PROJECTSTRIDER_API AEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemy();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	class AProjectStriderGameMode* GameMode;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	// forward decs for player and AI controller
	class AProjectStriderCharacter* PlayerRef;
	class AAIController* AICon;
	
	int Health = 100;
	
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float StoppingDistance = 100.f;
	
	FTimerHandle SeekPlayerTimer;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimMontage* EnemyAttackAnim;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool CanDealDamage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UBoxComponent* DamageCollision;
	
	UAnimInstance* AnimInstance;
	
	UFUNCTION(BlueprintCallable)
	void AttackAnimEnded();
	
	void OnAIMoveCompleted(FAIRequestID RequestID, const struct FPathFollowingResult& Result);
	
	UFUNCTION()
	void SeekPlayer();
	
	bool CanAttackPlayer;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class USphereComponent* AttackCollisionDetection;
	
	UFUNCTION()
	void OnPlayerAttackOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnPlayerAttackOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	UFUNCTION()
	void OnDealDamageOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void EnemyDeath();
	
	void DropPowerUp();
	
	UPROPERTY(EditDefaultsOnly)
	TArray<TSubclassOf<class APowerUpBase>> PowerUpClasses;
};
