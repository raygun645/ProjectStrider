// Fill out your copyright notice in the Description page of Project Settings.


#include "PowerUpBase.h"

#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "ProjectStrider/StriderFiles/Player/SharedComponents/ProjectStriderPickUpComponent.h"
#include "ProjectStrider/StriderFiles/Player/SharedComponents/RotationBounceComponent.h"


// Sets default values
APowerUpBase::APowerUpBase()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	PowerUpStaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("PowerUpStaticMeshComponent");
	PowerUpStaticMeshComponent->SetupAttachment(RootComponent);
	
	PowerUpPickUpComponent = CreateDefaultSubobject<UProjectStriderPickUpComponent>("PowerUpPickUpComponent");
	PowerUpPickUpComponent->SetupAttachment(PowerUpStaticMeshComponent);
	
	PowerUpParticleEffects = CreateDefaultSubobject<UNiagaraComponent>("PowerUpParticleEffectComponent");
	PowerUpParticleEffects->SetupAttachment(PowerUpStaticMeshComponent);
	
	PowerUpWaitLoopSoundComp = CreateDefaultSubobject<UAudioComponent>("PowerUpWaitLoopSoundComp");
	PowerUpWaitLoopSoundComp->SetupAttachment(PowerUpStaticMeshComponent);
	
	RotationBounceComponent = CreateDefaultSubobject<URotationBounceComponent>("RotationBounceComponent");
}

void APowerUpBase::DestroyPowerUp()
{
	Destroy();
}

// Called when the game starts or when spawned
void APowerUpBase::BeginPlay()
{
	Super::BeginPlay();
	
	PlayerREF = Cast<AProjectStriderCharacter>(GetWorld()->GetFirstPlayerController()->GetCharacter());
	if (PlayerREF == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerREF is nullptr"));
	}
	
	if (PowerUpPickUpComponent)
	{
		PowerUpPickUpComponent->OnComponentBeginOverlap.AddDynamic(this, &APowerUpBase::ActivetePowerUp);
	}
	
	if (PowerUpAppearSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PowerUpAppearSound, GetActorLocation());
	}
	
	// after a delay destroy the powerup (if idle time is set)
	if (PowerUpIdleTime > 0)
	{
		GetWorld()->GetTimerManager().SetTimer(PowerUpIdleTimerHandle, this, 
			&APowerUpBase::DestroyPowerUp, PowerUpIdleTime, false);
	}
	
}

void APowerUpBase::ActivetePowerUp(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Warning,TEXT("APowerUpBase::ActivetePowerup"));
	
	if (PlayerREF != nullptr && PlayerREF == OtherActor)
	{
		// play power up sound if one is set, shared behaviour
		if (PowerUpSound != nullptr)
		{
			UGameplayStatics::PlaySoundAtLocation(this, PowerUpSound, GetActorLocation());
			PlayerREF->OnPowerUpCollected.Broadcast(PowerUpName, PowerUpIcon);
		}
	}
}
