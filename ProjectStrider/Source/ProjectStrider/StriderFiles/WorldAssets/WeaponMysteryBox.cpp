// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponMysteryBox.h"
#include "ProjectStrider/StriderFiles/Player/Weapon/ProjectStriderPickUpComponent.h"


// Sets default values
AWeaponMysteryBox::AWeaponMysteryBox()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	// main box
	MysteryBoxMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("MysteryBoxMeshComponent");
	MysteryBoxMeshComponent->SetupAttachment(RootComponent);
	
	// lid for box
	MysteryBoxLidMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("MysteryBoxLidMeshComponent");
	MysteryBoxLidMeshComponent->SetupAttachment(MysteryBoxMeshComponent);
	
	// interaction for mystery box
	MysteryBoxInteractionComponent = CreateDefaultSubobject<UProjectStriderPickUpComponent>("MysteryBoxInteractionComponent");
	MysteryBoxInteractionComponent->SetupAttachment(MysteryBoxMeshComponent);
	
	// weapon in the box 
	BoxWeaponComponent = CreateDefaultSubobject<USkeletalMeshComponent>("BoxWeaponComponent");
	BoxWeaponComponent->SetupAttachment(MysteryBoxMeshComponent);
	
	// chosen weapon interaction component
	ChosenWeaponInteractionComponent = CreateDefaultSubobject<UProjectStriderPickUpComponent>("ChosenWeaponInteractionComponent");
	ChosenWeaponInteractionComponent->SetupAttachment(BoxWeaponComponent);
	
}

// Called when the game starts or when spawned
void AWeaponMysteryBox::BeginPlay()
{
	Super::BeginPlay();
#
	// bind to the pickup delegate
	if (MysteryBoxInteractionComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("Successful bind"))
		MysteryBoxInteractionComponent->OnPickUp.AddDynamic(this, &AWeaponMysteryBox::OnInteractWithBox);
	}
}

void AWeaponMysteryBox::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
}

void AWeaponMysteryBox::OnInteractWithBox(AProjectStriderCharacter* Character)
{
	/*
	 * The process of events should be as follows
	 *  1) Interaction component disables, Lid opens  
	 *  2) On a looping timer, the weapon skin changes to a different class and weapon
	 *  while it slowly raises to max height
	 *	3) After a set amount of time, Looping timer stops leaving the chosen weapon in the air
	 *	setting the Chosen weapon class, Weapon interaction component then activates
	 *	4a) When the weapon is interacted with, class & skeletalMesh are cleared, mesh location is
	 *	returned to base position, box lid closes, Weapon interaction is disabled and box interation is
	 *	re-enabled ready for re-interaction
	 *	4b) if the player leaves the weapon there for the duration of the weapon delay time, the same thing
	 *	as above happens
	 */
	
	UE_LOG(LogTemp, Warning, TEXT("PLAYER INTERACTED WITH BOX"))
}

