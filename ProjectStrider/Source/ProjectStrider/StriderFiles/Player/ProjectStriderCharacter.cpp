// Copyright Epic Games, Inc. All Rights Reserved.

#include "ProjectStriderCharacter.h"
#include "ProjectStrider/StriderFiles/Player/Weapon/ProjectStriderProjectile.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "SNegativeActionButton.h"
#include "SWarningOrErrorBox.h"
#include "Engine/LocalPlayer.h"
#include "ProjectStrider/StriderFiles/GameFiles/ProjectStriderGameMode.h"
#include "UI/GameOverWidget.h"
#include "UI/PlayerHUD.h"
#include "SharedComponents/ProjectStriderPickUpComponent.h"
#include "Weapon/ProjectStriderWeaponBase.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

//////////////////////////////////////////////////////////////////////////
// AProjectStriderCharacter

AProjectStriderCharacter::AProjectStriderCharacter()
{
	// Set size for collision capsule
	PlayerCollision = GetCapsuleComponent();
	PlayerCollision->InitCapsuleSize(55.f, 96.0f);
		
	// Create a CameraComponent	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCameraComponent->SetupAttachment(GetCapsuleComponent());
	FirstPersonCameraComponent->SetRelativeLocation(FVector(-10.f, 0.f, 60.f)); // Position the camera
	FirstPersonCameraComponent->bUsePawnControlRotation = true;

	// Create a mesh component that will be used when being viewed from a '1st person' view (when controlling this pawn)
	Mesh1P = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("CharacterMesh1P"));
	Mesh1P->SetOnlyOwnerSee(true);
	Mesh1P->SetupAttachment(FirstPersonCameraComponent);
	Mesh1P->bCastDynamicShadow = false;
	Mesh1P->CastShadow = false;
	Mesh1P->SetRelativeLocation(FVector(-30.f, 0.f, -150.f));
	
	PlayerHUDClass = nullptr;
	PlayerHUD = nullptr;
	PickUpComponent = nullptr;
	GameOverWidgetClass = nullptr;
	GameOverWidget = nullptr;

}

//////////////////////////////////////////////////////////////////////////// Input

void AProjectStriderCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void AProjectStriderCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Interacting
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Triggered, this, &AProjectStriderCharacter::Interact);
		
		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AProjectStriderCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AProjectStriderCharacter::Look);
	}
	else
	{
		UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AProjectStriderCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	PlayerCon = GetController<APlayerController>();
	
	PlayerCollision->OnComponentBeginOverlap.AddDynamic(this, &AProjectStriderCharacter::OnPlayerOverlapBegin);
	PlayerCollision->OnComponentEndOverlap.AddDynamic(this, &AProjectStriderCharacter::OnPlayerOverlapEnd);
	
	GameMode = Cast<AProjectStriderGameMode>(GetWorld()->GetAuthGameMode());
	
	if (PlayerHUDClass)
	{
		check(PlayerCon);
		PlayerHUD = CreateWidget<UUserWidget>(PlayerCon, PlayerHUDClass);
		
		check(PlayerHUD)
		PlayerHUD->AddToPlayerScreen();
		//PlayerHUD->ShowStats(GameMode->GetScore(), GameMode->GetWave());
	}
}

void AProjectStriderCharacter::EndPlay(const EEndPlayReason::Type EndPlay)
{
	if (PlayerHUD)
	{
		PlayerHUD->RemoveFromParent();
		PlayerHUD = nullptr;
	}
	
	Super::EndPlay(EndPlay);
}

void AProjectStriderCharacter::ModifyHealth(float ModifiedHealth)
{
	Health += ModifiedHealth;
	Health = FMath::Clamp(Health, 0, MaxHealth);
	
	if (ModifiedHealth < 0) // damage
	{
		OnHealthUpdate.Broadcast(Health, MaxHealth, true);
	}
	else
	{
		OnHealthUpdate.Broadcast(Health, MaxHealth, false);
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Health = %f"), Health);
	
	if (Health <= 0)
	{
		if (GameOverWidgetClass)
		{
			if (!GameOverWidget)
			{
				check(PlayerCon);
				GameOverWidget = CreateWidget<UGameOverWidget>(PlayerCon, GameOverWidgetClass);
				check(GameOverWidget)
				GameOverWidget->AddToPlayerScreen();
			}
		}
	}
}

void AProjectStriderCharacter::OnPlayerOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	PickUpComponent = Cast<UProjectStriderPickUpComponent>(OtherComp);
	if (PickUpComponent)
	{
		FString HUDText = "Press E to ";
		
		if (PickUpComponent->PickupCost > 0)
		{
			HUDText.Append("buy - Score cost: ");
			HUDText.AppendInt(PickUpComponent->PickupCost);
			
			//PlayerHUD->ChangeText(FText::FromString(HUDText));
			
		}
		else // for box weapons or other non cost items
		{
			HUDText.Append("pick up weapon");
		}
		
		OnOverlapUIUpdate.Broadcast(HUDText);
	}
}

void AProjectStriderCharacter::OnPlayerOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	PickUpComponent = Cast<UProjectStriderPickUpComponent>(OtherComp);
	if (PickUpComponent)
	{
		if (PlayerHUD)
		{
			//PlayerHUD->ChangeText(FText::FromString(""));
			OnOverlapUIUpdate.Broadcast("");
			
		}
	}
	PickUpComponent = nullptr;
}

void AProjectStriderCharacter::Interact()
{
	UE_LOG(LogTemp, Warning, TEXT("Interacting with PickUpComponent"));
	
	if (PickUpComponent)
	{
		int CurrentScore = GameMode->GetScore();
		
		if (CurrentScore >= PickUpComponent->PickupCost)
		{
			GameMode->ModifyScore(-PickUpComponent->PickupCost);
			//PlayerHUD->ChangeText(FText::FromString(" "));
			
			PickUpComponent->DoInteract(this);
			PickUpComponent = nullptr;
			
			//OnOverlapUIUpdate.Broadcast("");
			
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Not enough points"));
		}
	}
}

void AProjectStriderCharacter::UpdateWeaponData()
{
	if (CurrentWeapon)
	{
		UE_LOG(LogTemp, Warning, TEXT("OOOOOOOO DATA FOR WEAPON"))
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("nope for weapon"))
	}
}


void AProjectStriderCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add movement 
		AddMovementInput(GetActorForwardVector(), MovementVector.Y);
		AddMovementInput(GetActorRightVector(), MovementVector.X);
	}
}

void AProjectStriderCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}