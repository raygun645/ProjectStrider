// Copyright Epic Games, Inc. All Rights Reserved.

#include "ProjectStriderPickUpComponent.h"

#include "Kismet/GameplayStatics.h"
#include "ProjectStrider/StriderFiles/GameFiles/ProjectStriderGameMode.h"

void UProjectStriderPickUpComponent::DoInteract(AProjectStriderCharacter* Character)
{
	if (IsPerk)
	{
		Character->ModifyHealth(100);
	}
	else
	{
		// Unregister from the Overlap Event so it is no longer triggered
		OnComponentBeginOverlap.RemoveAll(this);
		// Notify that the actor is being picked up
		OnPickUp.Broadcast(Character);
	}
	
	if (PickUpSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PickUpSound, Character->GetActorLocation());
	}
	
	Deactivate();
}

void UProjectStriderPickUpComponent::ActivatePowerUp()
{
	GameMode->KillEnemies();
}

UProjectStriderPickUpComponent::UProjectStriderPickUpComponent()
{
	// Setup the Sphere Collision
	SphereRadius = 32.f;
}

void UProjectStriderPickUpComponent::BeginPlay()
{
	Super::BeginPlay();
	
	GameMode = Cast<AProjectStriderGameMode>(GetWorld()->GetAuthGameMode());

	// Register our Overlap Event
	OnComponentBeginOverlap.AddDynamic(this, &UProjectStriderPickUpComponent::OnSphereBeginOverlap);
}

void UProjectStriderPickUpComponent::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// // Checking if it is a First Person Character overlapping
	// AProjectStriderCharacter* Character = Cast<AProjectStriderCharacter>(OtherActor);
	// if(Character != nullptr)
	// {
	// 	if (PickupCost <= 0 && IsPowerUp == true)
	// 	{
	// 		//DoInteract(Character);
	// 		ActivatePowerUp();
	// 	}
	// }
}
