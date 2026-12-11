// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy.h"
#include "ProjectStrider/StriderFiles/Player/ProjectStriderCharacter.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Navigation/PathFollowingComponent.h"
#include "ProjectStrider/StriderFiles/GameFiles/ProjectStriderGameMode.h"
#include "ProjectStrider/StriderFiles/WorldAssets/PowerUps/PowerUpBase.h"

// Sets default values
AEnemy::AEnemy()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	AttackCollisionDetection = CreateDefaultSubobject<USphereComponent>(TEXT("PlayerAttackCollisionDetection"));
	AttackCollisionDetection->SetupAttachment(RootComponent);
	
	DamageCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("DamageCollision"));
	DamageCollision->SetupAttachment(GetMesh(), "hand_rSocket");
}

// Called when the game starts or when spawned
void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	// overlap bindings
	AttackCollisionDetection->OnComponentBeginOverlap.AddDynamic(this,&AEnemy::OnPlayerAttackOverlapBegin);
	AttackCollisionDetection->OnComponentEndOverlap.AddDynamic(this, &AEnemy::OnPlayerAttackOverlapEnd);
	
	PlayerRef = Cast<AProjectStriderCharacter>(GetWorld()->GetFirstPlayerController()->GetCharacter());
	
	AICon = Cast<AAIController>(GetController());
	AICon->GetPathFollowingComponent()->OnRequestFinished.AddUObject(this, &AEnemy::OnAIMoveCompleted);
	AICon->GetBlackboardComponent()->SetValueAsObject("PlayerREF", PlayerRef);
	
	AnimInstance = GetMesh()->GetAnimInstance();
	
	DamageCollision->OnComponentBeginOverlap.AddDynamic(this, &AEnemy::OnDealDamageOverlapBegin);
	
	GameMode = Cast<AProjectStriderGameMode>(GetWorld()->GetAuthGameMode());
	
	//SeekPlayer();
	
}

// Called every frame
void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

float AEnemy::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator,
	AActor* DamageCauser)
{
	UE_LOG(LogTemp, Warning, TEXT("EnemyDamaged"))
	UE_LOG(LogTemp, Warning, TEXT("Health = %d"), Health);
	Health -= DamageAmount;
	
	GameMode->ModifyScore(10);
	
	if (Health <= 0.f)
	{
		GameMode->ModifyScore(100);
		EnemyDeath();
	}
	
	return DamageAmount;
}

void AEnemy::AttackAnimEnded()
{
	if (CanAttackPlayer)
	{
		AnimInstance->Montage_Play(EnemyAttackAnim);
	}
}

void AEnemy::OnAIMoveCompleted(FAIRequestID RequestID, const struct FPathFollowingResult& Result)
{
	if (CanAttackPlayer)
	{
		GetWorld()->GetTimerManager().ClearTimer(SeekPlayerTimer);
		
		AnimInstance->Montage_Play(EnemyAttackAnim);
	}
}

void AEnemy::SeekPlayer()
{
	// really not great way of doing this
	
	GetWorld()->GetTimerManager().SetTimer(SeekPlayerTimer, this, &AEnemy::SeekPlayer, 0.25f, true);
	
	if (AnimInstance->Montage_IsPlaying(EnemyAttackAnim))
	{
		UE_LOG(LogTemp, Warning, TEXT("Montage still playing"))
	}
	else if (PlayerRef)
	{
		AICon->MoveToLocation(PlayerRef->GetActorLocation(), StoppingDistance, true);
	}
	else
	{
		PlayerRef = Cast<AProjectStriderCharacter>(GetWorld()->GetFirstPlayerController()->GetCharacter());
		SeekPlayer();
	}
}

void AEnemy::OnPlayerAttackOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	PlayerRef = Cast<AProjectStriderCharacter>(OtherActor);
	
	if (PlayerRef)
	{
		CanAttackPlayer = true;
		UE_LOG(LogTemp, Warning, TEXT("Attacking"))
	}
	
}

void AEnemy::OnPlayerAttackOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	PlayerRef = Cast<AProjectStriderCharacter>(OtherActor);
	
	if (PlayerRef)
	{
		CanAttackPlayer = false;
		UE_LOG(LogTemp, Warning, TEXT("Stopping attack"))
		SeekPlayer();
	}
}

void AEnemy::OnDealDamageOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	PlayerRef = Cast<AProjectStriderCharacter>(OtherActor);
	
	if (PlayerRef && CanDealDamage)
	{
		UE_LOG(LogTemp, Warning, TEXT("Damage"))
		PlayerRef->ModifyHealth(-25.0f);
	}
}

void AEnemy::EnemyDeath()
{
	GameMode->EnemyDied();
	DropPowerUp();
	Destroy();
}

void AEnemy::DropPowerUp()
{
	int Probability = FMath::RandRange(0, 100);
	
	if (Probability <= 10)
	{
		// spawn a random powerup
		int Random = FMath::RandRange(0, PowerUpClasses.Num() - 1);
		GetWorld()->SpawnActor<APowerUpBase>(PowerUpClasses[Random], GetActorTransform());
	}
}
