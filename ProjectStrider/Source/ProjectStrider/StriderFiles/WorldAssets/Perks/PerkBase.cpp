// Fill out your copyright notice in the Description page of Project Settings.


#include "PerkBase.h"

#include "NiagaraComponent.h"
#include "Components/AudioComponent.h"
#include "ProjectStrider/StriderFiles/Player/SharedComponents/ProjectStriderPickUpComponent.h"


// Sets default values
APerkBase::APerkBase()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	PerkMachineStaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("PerkMachineStaticMeshComponent");
	PerkMachineStaticMeshComponent->SetupAttachment(RootComponent);
	
	PerkMachineSignStaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("PerkSignStaticMeshComponent");
	PerkMachineSignStaticMeshComponent->SetupAttachment(PerkMachineStaticMeshComponent);
	
	PerkPickUpComponent = CreateDefaultSubobject<UProjectStriderPickUpComponent>("PerkPickUpComponent");
	PerkPickUpComponent->SetupAttachment(PerkMachineStaticMeshComponent);
	
	PerkParticleEffects = CreateDefaultSubobject<UNiagaraComponent>("PerkParticleEffectComponent");
	PerkParticleEffects->SetupAttachment(PerkMachineStaticMeshComponent);
	
	PerkJingleSoundComponent = CreateDefaultSubobject<UAudioComponent>("PerkJingleSoundComp");
	PerkJingleSoundComponent->SetupAttachment(PerkMachineStaticMeshComponent);
}

// Called when the game starts or when spawned
void APerkBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (PerkPickUpComponent)
	{
		PerkPickUpComponent->OnPickUp.AddDynamic(this, &APerkBase::ActivatePerk);
	}
	
	if (PerkJingleSoundComponent->Sound != nullptr)
	{
		PerkJingleSoundComponent->Play();
	}
	
}

void APerkBase::ActivatePerk(class AProjectStriderCharacter* Character)
{
	UE_LOG(LogTemp, Warning,TEXT("APerkBase::ActivetePerk"));
	
	// seeing if calling it in the parent will call it from each child rather than needing this in each child
	Character->OnPerkCollected.Broadcast(PerkName, PerkIcon, PerkColor);
}

void APerkBase::OnPerkCollection()
{
	//disable the collision on the perk pick up to stop perks being collected twice
	PerkPickUpComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
