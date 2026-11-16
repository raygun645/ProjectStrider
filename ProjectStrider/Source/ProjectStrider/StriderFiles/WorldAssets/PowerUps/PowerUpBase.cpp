// Fill out your copyright notice in the Description page of Project Settings.


#include "PowerUpBase.h"

#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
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
	
	RotationBounceComponent = CreateDefaultSubobject<URotationBounceComponent>("RotationBounceComponent");
}

// Called when the game starts or when spawned
void APowerUpBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (PowerUpPickUpComponent)
	{
		PowerUpPickUpComponent->OnComponentBeginOverlap.AddDynamic(this, &APowerUpBase::ActivetePowerUp);
	}
	
}

void APowerUpBase::ActivetePowerUp(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Warning,TEXT("APowerUpBase::ActivetePowerup"));
}
