// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponMysteryBox.h"

#include "Kismet/GameplayStatics.h"
#include "ProjectStrider/StriderFiles/Player/SharedComponents/ProjectStriderPickUpComponent.h"
#include "ProjectStrider/StriderFiles/Player/Weapon/ProjectStriderWeaponBase.h"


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
	
	// chosen weapon interaction component (No collision to begin with)
	ChosenWeaponInteractionComponent = CreateDefaultSubobject<UProjectStriderPickUpComponent>("ChosenWeaponInteractionComponent");
	ChosenWeaponInteractionComponent->SetupAttachment(BoxWeaponComponent);
	ChosenWeaponInteractionComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
}

// Called when the game starts or when spawned
void AWeaponMysteryBox::BeginPlay()
{
	Super::BeginPlay();
#
	// bind to the pickup delegate for both interaction comps, if one doesnt work, box shouldnt work ether
	if (MysteryBoxInteractionComponent && ChosenWeaponInteractionComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("Successful bind"))
		MysteryBoxInteractionComponent->OnPickUp.AddDynamic(this, &AWeaponMysteryBox::OpenMysteryBox);
		ChosenWeaponInteractionComponent->OnPickUp.AddDynamic(this, &AWeaponMysteryBox::OnInteractionWithBoxWeapon);
	}
	
	if (MysteryBoxBuildup)
	{
		MysteryBoxSpinTime = MysteryBoxBuildup->GetDuration();
	}
}

void AWeaponMysteryBox::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
}

void AWeaponMysteryBox::OpenMysteryBox(AProjectStriderCharacter* Character)
{
	MysteryBoxInteractionComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	// once a lid has been created add lid opening logic
	
	if (MysteryBoxBuildup)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), MysteryBoxBuildup, GetActorLocation());
	}
	
	// looping timer for swapping weapon 
	GetWorld()->GetTimerManager().SetTimer(MysteryBoxSwapTimerHandle,
		this, 
		&AWeaponMysteryBox::SwapBoxWeapon, 
		MysteryBoxSwapTime, 
		true);
	
	GetWorld()->GetTimerManager().SetTimer(MysteryBoxSpinTimerHandle,
		this, 
		&AWeaponMysteryBox::StopMysteryBox, 
		MysteryBoxSpinTime, 
		false);
	
	// add code logic for lerping weapon from A to B
	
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

void AWeaponMysteryBox::SwapBoxWeapon()
{
	/*
	 * Get a random number, set the chosen class then set the mesh of the weapon from the chosen class
	 */
	int32 RandomIndex = FMath::RandRange(0, MysteryBoxWeaponClasses.Num() - 1);
	ChosenBoxWeaponClass = MysteryBoxWeaponClasses[RandomIndex];
	
	if (ChosenBoxWeaponClass)
	{
		AProjectStriderWeaponBase* BaseWeapon = Cast<AProjectStriderWeaponBase>(ChosenBoxWeaponClass.GetDefaultObject());
		
		if (BaseWeapon)
		{
			BoxWeaponComponent->SetSkeletalMesh(BaseWeapon->WeaponMeshComponent->GetSkeletalMeshAsset());
			UE_LOG(LogTemp, Warning, TEXT("BOX WEAPON SWAPPED"))
		}
	}
}

void AWeaponMysteryBox::StopMysteryBox()
{
	/*
	 * clear timer for spin, set the interaction for the weapon active then 
	 * set delay timer for interaction or non interaction
	 */
	if (GetWorld()->GetTimerManager().IsTimerActive(MysteryBoxSwapTimerHandle))
	{
		GetWorld()->GetTimerManager().ClearTimer(MysteryBoxSwapTimerHandle);
	}
	
	ChosenWeaponInteractionComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	
	if (ChosenWeaponSound)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), ChosenWeaponSound, GetActorLocation());
	}
	
	UE_LOG(LogTemp, Warning, TEXT("BOX STOPPED, COLLECT WEAPON"))
	
	GetWorld()->GetTimerManager().SetTimer(MysteryBoxDelayTimerHandle,
		this, 
		&AWeaponMysteryBox::OnNonInteractionWithBoxWeapon, 
		MysteryBoxDelayTime, 
		false);
}

void AWeaponMysteryBox::CloseMysteryBox()
{
	/*
	 *	Set weapon class and skeletal mesh to null then reactivate the box interaction component
	 *	
	 *	Also clear any and all timers on the box
	 */
	
	ChosenBoxWeaponClass = nullptr;
	BoxWeaponComponent->SetSkeletalMesh(nullptr);
	
	GetWorld()->GetTimerManager().ClearAllTimersForObject(this);
	
	MysteryBoxInteractionComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	
	UE_LOG(LogTemp, Warning, TEXT("BOX CLOSED"))
	
}

void AWeaponMysteryBox::OnInteractionWithBoxWeapon(class AProjectStriderCharacter* Character)
{
	// start with the BP version first to get it working but its the same thing in each weapons BP
	UE_LOG(LogTemp, Warning, TEXT("COLLECTED WEAPON FROM BOX"))
	ChosenWeaponInteractionComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	CloseMysteryBox();
}

void AWeaponMysteryBox::OnNonInteractionWithBoxWeapon()
{
	// disable weapon interaction and then call to close the box
	UE_LOG(LogTemp, Warning, TEXT("TOO LATE BOX CLOSED"))
	ChosenWeaponInteractionComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	CloseMysteryBox();
}

