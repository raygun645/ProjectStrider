// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectStriderWeaponBase.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "NiagaraFunctionLibrary.h"
#include "ProjectStrider/StriderFiles/Player/SharedComponents/ProjectStriderPickUpComponent.h"
#include "ProjectStriderProjectile.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "ProjectStrider/StriderFiles/Player/SharedComponents/RotationBounceComponent.h"


// Sets default values
AProjectStriderWeaponBase::AProjectStriderWeaponBase()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	WeaponMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	WeaponMeshComponent->SetupAttachment(RootComponent);
	
	PickUpComponent = CreateDefaultSubobject<UProjectStriderPickUpComponent>(TEXT("PickUpComponent"));
	PickUpComponent->SetupAttachment(WeaponMeshComponent);
	
	MuzzleComponent = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzleComponent"));
	MuzzleComponent->SetupAttachment(WeaponMeshComponent);
	
	RotationBounceComponent = CreateDefaultSubobject<URotationBounceComponent>(TEXT("RotationBounce"));
	
	// Default offset from the character location for projectiles to spawn
	MuzzleOffset = FVector(100.0f, 0.0f, 10.0f);
}

// Called when the game starts or when spawned
void AProjectStriderWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AProjectStriderWeaponBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AProjectStriderWeaponBase::AttachWeapon(AProjectStriderCharacter* TargetCharacter)
{
	Character = TargetCharacter;

	// Check that the character is valid, and has no weapon component yet
	if (Character == nullptr)
	{
		return false;
	}
	
	TArray<AActor*> ActorsAttached;
	Character->GetAttachedActors(ActorsAttached);
	
	for (AActor* Actor : ActorsAttached)
	{
		AProjectStriderWeaponBase* Weapon = Cast<AProjectStriderWeaponBase>(Actor);
		
		if (Weapon)
		{
			UE_LOG(LogTemp, Warning, TEXT("OTHER GUN DETECTED, DESTORYING"));
			Character->CurrentWeapon = nullptr;
			Actor->Destroy();
		}
		
	}
	
	// Attach the weapon to the First Person Character
	FAttachmentTransformRules AttachmentRules(EAttachmentRule::SnapToTarget, true);
	
	if (this->ActorHasTag("Pistol"))
	{
		AttachToComponent(Character->GetMesh1P(), AttachmentRules, FName(TEXT("PistolGripPoint")));	
	}
	else
	{
		AttachToComponent(Character->GetMesh1P(), AttachmentRules, FName(TEXT("GripPoint")));
	}
	

	// Set up action bindings
	if (APlayerController* PlayerController = Cast<APlayerController>(Character->GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			// Set the priority of the mapping to 1, so that it overrides the Jump action with the Fire action when using touch input
			Subsystem->AddMappingContext(WeaponMappingContext, 1);
		}

		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerController->InputComponent))
		{
			// Fire
			EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &AProjectStriderWeaponBase::StartFire);
			EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed, this, &AProjectStriderWeaponBase::StopFire);
			EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Triggered, this, &AProjectStriderWeaponBase::Reload);
		}
	}
	
	Character->CurrentWeapon = this;
	
	CurrentAmmo = MaxAmmo;
	CurrentAmmoReserves = MaxAmmoReserves;
	
	Character->OnAmmoUpdate.Broadcast(CurrentAmmo);
	Character->OnReserveUpdate.Broadcast(CurrentAmmoReserves);
	
	if (WeaponFireAnimation != nullptr)
	{
		ShotDelay = WeaponFireAnimation->GetPlayLength();
	}
	
	CanShoot = true;
	
	if (RotationBounceComponent)
	{
		RotationBounceComponent->DestroyComponent();
	}
	
	// reset and then multiply, stops stacking multiplications
	
	if (WeaponReloadAnimation)
	{
		WeaponReloadAnimation->RateScale = 1;
		WeaponReloadAnimation->RateScale *= Character->CharacterReloadMultiplier;
	}
	
	return true;
}

void AProjectStriderWeaponBase::StartFire()
{
	if (IsSemiAutomatic == true)
	{
		SemiAutoFire();
	}
	else if (IsAutomatic == true)
	{
		FullAutoFire();
	}
	else if (IsBoltOrPumpAction == true)
	{
		BoltOrPumpFire();
	}
}

void AProjectStriderWeaponBase::StopFire()
{
	
	UE_LOG(LogTemp, Warning, TEXT("Stop"))
	// clear full auto timer if needed
	if (GetWorld()->GetTimerManager().IsTimerActive(FullAutoTimerHandle))
	{
		GetWorld()->GetTimerManager().ClearTimer(FullAutoTimerHandle);
	}
	
}

void AProjectStriderWeaponBase::SemiAutoFire()
{
	UE_LOG(LogTemp, Warning, TEXT("Start"))
	FireProjectile();
}

void AProjectStriderWeaponBase::FullAutoFire()
{
	UE_LOG(LogTemp, Warning, TEXT("FULL AUTO FIRE start"))
	
	FireProjectile();
	// start full auto timer
	GetWorld()->GetTimerManager().SetTimer(FullAutoTimerHandle,
		this, 
		&AProjectStriderWeaponBase::FireProjectile,
		FireRate,
		true);
					
	UE_LOG(LogTemp, Warning, TEXT("full auto Timer started"))
}

void AProjectStriderWeaponBase::BoltOrPumpFire()
{
	FireProjectile();
	
	if (!GetWorld()->GetTimerManager().IsTimerActive(ShotDelayTimerHandle))
	{
		GetWorld()->GetTimerManager().SetTimer(ShotDelayTimerHandle,
		this, 
		&AProjectStriderWeaponBase::SetCanShoot,
		ShotDelay,
		false);
					
		UE_LOG(LogTemp, Warning, TEXT("bolt/pump Timer started"))
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("bolt/pump Timer active"))
	}
	
	
}

void AProjectStriderWeaponBase::FireProjectile()
{
	if (Character == nullptr || Character->GetController() == nullptr)
	{
		return;
	}

	// Try and fire a projectile
	if (ProjectileClass != nullptr)
	{
		UWorld* const World = GetWorld();
		if (World != nullptr)
		{
			APlayerController* PlayerController = Cast<APlayerController>(Character->GetController());
			if (PlayerController != nullptr)
			{
				if (CurrentAmmo > 0 && CanShoot == true)
				{
					const FRotator SpawnRotation  = PlayerController->PlayerCameraManager->GetCameraRotation();
					// MuzzleOffset is in camera space, so transform it to world space before offsetting from the character location to find the final muzzle position
					const FVector SpawnLocation = MuzzleComponent->GetComponentLocation();
	
					//Set Spawn Collision Handling Override
					FActorSpawnParameters ActorSpawnParams;
					ActorSpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;
	
					if (GunshotSystem)
					{
						// put this back after testing
						//FRotator RotationOffset(0.f,0.f,270.f);
					
						//UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), GunshotSystem, MuzzleComponent->GetComponentLocation(), RotationOffset);
						UNiagaraFunctionLibrary::SpawnSystemAttached(GunshotSystem, WeaponMeshComponent, "Socket_Barrel", FVector(0), RotationOffset, EAttachLocation::SnapToTargetIncludingScale, true);
					}
				
					FTransform FireTransform = CalculateProjectileTransform(GetWeaponTargetLocation());
				
					// Spawn the projectile at the muzzle
					AProjectStriderProjectile* Bullet = World->SpawnActor<AProjectStriderProjectile>(ProjectileClass, FireTransform, ActorSpawnParams);
					UE_LOG(LogTemp, Warning, TEXT("Bullet spawn: Damage = %f"), Bullet->Damage);
					Bullet->Damage = WeaponDamage *= Character->CharacterDamageMultiplier;
					UE_LOG(LogTemp, Warning, TEXT("Bullet spawn: Damage = %f"), Bullet->Damage);
					
					// if bolt or pump, force a wait until re-racked
					if (IsBoltOrPumpAction == true)
					{
						CanShoot = false;
					}
					
					// deincrement ammo
					CurrentAmmo--;
					Character->OnAmmoUpdate.Broadcast(CurrentAmmo);
					
					// Try and play the sound if specified
					if (FireSound != nullptr)
					{
						UGameplayStatics::PlaySoundAtLocation(this, FireSound, Character->GetActorLocation());
					}
	
					// Try and play a firing animation if specified
					if (PlayerFireAnimation != nullptr)
					{
						UE_LOG(LogTemp, Warning, TEXT("Anim isnt null"))
						// Get the animation object for the arms mesh
						UAnimInstance* AnimInstance = Character->GetMesh1P()->GetAnimInstance();
						if (AnimInstance != nullptr)
						{
							UE_LOG(LogTemp, Warning, TEXT("Instance isnt null"))
							AnimInstance->Montage_Play(PlayerFireAnimation, 1.f);
							//Character->PlayAnimMontage(PlayerFireAnimation);
						}
					}
					if (WeaponFireAnimation != nullptr)
					{
						// just play the animation once from the skeletal mesh and a delay sound if needed
						WeaponMeshComponent->PlayAnimation(WeaponFireAnimation, false);
						if (DelaySound != nullptr)
						{
							UGameplayStatics::PlaySoundAtLocation(this, DelaySound, Character->GetActorLocation());
						}
					}
				}
				else if (CurrentAmmo <= 0)
				{
					if (NoAmmoSound != nullptr)
					{
						// No ammo but not reloaded
						UGameplayStatics::PlaySoundAtLocation(this, NoAmmoSound, Character->GetActorLocation());
					}
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("CANNOT SHOOT, FALSE"))
				}
			}
		}
	}
	
}

void AProjectStriderWeaponBase::Reload()
{
	if (CurrentAmmo < MaxAmmo && CurrentAmmoReserves > 0) // if we can reload
	{
		// if we have less reserves than our max ammo, fill current from whats left
		if (CurrentAmmoReserves < MaxAmmo) 
		{
			CurrentAmmo = CurrentAmmoReserves;
			CurrentAmmoReserves -= CurrentAmmo;
		}
		else // we have enough reserves to fill our ammo
		{
			int BulletsRemaining = CurrentAmmo;
			CurrentAmmo = MaxAmmo;
			CurrentAmmoReserves += BulletsRemaining;
			CurrentAmmoReserves -= CurrentAmmo;
		}
		
		Character->OnAmmoUpdate.Broadcast(CurrentAmmo);
		Character->OnReserveUpdate.Broadcast(CurrentAmmoReserves);
	
		if (WeaponReloadAnimation)
		{
			UE_LOG(LogTemp, Warning, TEXT("Reload in rate is: %f"), WeaponReloadAnimation->RateScale)
			//WeaponMeshComponent->PlayAnimation(WeaponReloadAnimation, false);
			
			
			
			UE_LOG(LogTemp, Warning, TEXT("Reload in rate is: %f"), WeaponReloadAnimation->RateScale)
			WeaponMeshComponent->PlayAnimation(WeaponReloadAnimation, false);
		}
		
		if (ReloadSound != nullptr) // play reload sound
		{
			UGameplayStatics::PlaySoundAtLocation(this, ReloadSound, Character->GetActorLocation());
		}
	}
	
	UE_LOG(LogTemp, Warning, TEXT("You have: %d ammo and %d reserves left"), CurrentAmmo, CurrentAmmoReserves);
}

void AProjectStriderWeaponBase::SetCanShoot()
{
	CanShoot = true;
	UE_LOG(LogTemp, Warning, TEXT("Timer over"))
}

void AProjectStriderWeaponBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// ensure we have a character owner
	if (Character != nullptr)
	{
		// remove the input mapping context from the Player Controller
		if (APlayerController* PlayerController = Cast<APlayerController>(Character->GetController()))
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
			{
				Subsystem->RemoveMappingContext(WeaponMappingContext);
			}
		}
	}

	// maintain the EndPlay call chain
	Super::EndPlay(EndPlayReason);
}

FVector AProjectStriderWeaponBase::GetWeaponTargetLocation() //Attempting to reverse engineer the 5.8 shooting logic
{
	FHitResult OutHit;
	
	const FVector Start = Character->GetFirstPersonCameraComponent()->GetComponentLocation();
	const FVector End = Start + (Character->GetFirstPersonCameraComponent()->GetForwardVector() * 10000.f);
	
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	QueryParams.AddIgnoredActor(Character);

	GetWorld()->LineTraceSingleByChannel(OutHit, Start, End, ECC_Visibility, QueryParams);
	
	return OutHit.bBlockingHit ? OutHit.ImpactPoint : OutHit.TraceEnd; // return ether the end of the trace or the hit
}

FTransform AProjectStriderWeaponBase::CalculateProjectileTransform(const FVector& TargetLocation) const
{
	// find the muzzle location on this gun
	const FVector MuzzleLoc = MuzzleComponent->GetComponentLocation();

	// calculate the spawn location ahead of the muzzle
	const FVector SpawnLoc = MuzzleLoc + ((TargetLocation - MuzzleLoc).GetSafeNormal() * 1.f);

	// find the aim rotation vector while applying some variance to the target 
	const FRotator AimRot = UKismetMathLibrary::FindLookAtRotation(SpawnLoc, TargetLocation + (UKismetMathLibrary::RandomUnitVector() * 1.f));
	
	// return the built transform
	return FTransform(AimRot, SpawnLoc, FVector::OneVector);	
}

