// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponWallBuy.h"

#include "ProjectStrider/StriderFiles/Player/SharedComponents/ProjectStriderPickUpComponent.h"
#include "ProjectStrider/StriderFiles/Player/Weapon/ProjectStriderWeaponBase.h"


// Sets default values
AWeaponWallBuy::AWeaponWallBuy()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	WallBuyMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WallBuyMesh"));
	WallBuyMeshComponent->SetupAttachment(RootComponent);
	
	WallBuyWeaponComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WallBuyWeapon"));
	WallBuyWeaponComponent->SetupAttachment(WallBuyMeshComponent);
	
	PickUpComponent = CreateDefaultSubobject<UProjectStriderPickUpComponent>(TEXT("PickUpComponent"));
	PickUpComponent->SetupAttachment(WallBuyWeaponComponent);
}
	

// Called when the game starts or when spawned
void AWeaponWallBuy::BeginPlay()
{
	Super::BeginPlay();
	
}

void AWeaponWallBuy::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	// get the base weapon for its components
	if (WallBuyWeaponClass)
	{
		AProjectStriderWeaponBase* BaseWeapon = Cast<AProjectStriderWeaponBase>(WallBuyWeaponClass.GetDefaultObject());
		
		if (BaseWeapon)
		{
			WallBuyWeaponComponent->SetSkeletalMesh(BaseWeapon->WeaponMeshComponent->GetSkeletalMeshAsset());
		}
	}
}


