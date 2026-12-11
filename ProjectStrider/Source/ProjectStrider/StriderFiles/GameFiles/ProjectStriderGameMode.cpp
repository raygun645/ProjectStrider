// Copyright Epic Games, Inc. All Rights Reserved.

#include "ProjectStriderGameMode.h"

#include "EngineUtils.h"
#include "NavigationSystem.h"
#include "AI/NavigationSystemBase.h"
#include "Components/CapsuleComponent.h"
#include "ProjectStrider/StriderFiles/AI/Enemy.h"
#include "ProjectStrider/StriderFiles/Player/ProjectStriderCharacter.h"
#include "ProjectStrider/StriderFiles/Player/UI/PlayerHUD.h"
#include "UObject/ConstructorHelpers.h"

AProjectStriderGameMode::AProjectStriderGameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	// static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/ProjectStrider/Player/BP_FirstPersonCharacter.BP_FirstPersonCharacter"));
	// DefaultPawnClass = PlayerPawnClassFinder.Class;

}

void AProjectStriderGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	NavArea = FNavigationSystem::GetCurrent<UNavigationSystemV1>(this);
	
	PlayerRef = Cast<AProjectStriderCharacter>(GetWorld()->GetFirstPlayerController()->GetCharacter());
	
	SpawnDelay = 5;
	SpawnRate = 1;
	AmountOfEnemies = 5;
	EnemyMaxAlive = 30;
	WaveNumber = 4;
	
	Score = 400;
	
	OnRoundUpdate.Broadcast(0);
	OnPointsUpdate.Broadcast(400);
	
	StartWave();
}

void AProjectStriderGameMode::SpawnEnemy()
{
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	
	if (NavArea)
	{
		if (EnemiesAlive >= EnemyMaxAlive)
		{
			GetWorld()->GetTimerManager().ClearTimer(SpawnerTimerHandle);
		}
		else
		{
			if (EnemiesToSpawn > 0)
			{
				int RandomIndex = FMath::RandRange(0, EnemySpawnArray.Num() - 1);
				TSubclassOf<AEnemy> ChosenEnemy = EnemySpawnArray[RandomIndex];
				if (ChosenEnemy)
				{
					AEnemy* EnemyBase = Cast<AEnemy>(ChosenEnemy.GetDefaultObject());
					if (EnemyBase)
					{
						NavArea->K2_GetRandomLocationInNavigableRadius(GetWorld(), FVector::Zero(), RandomLocation, 3000.f);
						FRotator Rotation(0.0f,0.0f,0.0f);
						// scale z by the enemies half height
						RandomLocation.Z += EnemyBase->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		
						GetWorld()->SpawnActor<AEnemy>(ChosenEnemy, RandomLocation, Rotation, SpawnParams);
						
						UE_LOG(LogTemp, Warning, TEXT("Enemy spawned was: %s"), *ChosenEnemy->GetName())
						
						EnemiesAlive++;
						EnemiesToSpawn--;
					}
				}
			}
			else if (EnemiesAlive <= 0)
			{
				StartWave();
			}
			else
			{
				GetWorld()->GetTimerManager().ClearTimer(SpawnerTimerHandle);
			}
		}
	}
}

void AProjectStriderGameMode::EnemyDied()
{
	EnemiesAlive--;
	if (!GetWorld()->GetTimerManager().IsTimerActive(SpawnerTimerHandle))
	{
		GetWorld()->GetTimerManager().SetTimer(SpawnerTimerHandle, this, &AProjectStriderGameMode::SpawnEnemy, SpawnRate, true);
	}
}

void AProjectStriderGameMode::StartWave()
{
	EnemiesToSpawn = AmountOfEnemies;
	WaveNumber++;
	
	// add runners from wave 5 onwards
	if (WaveNumber == 5)
	{
		 EnemySpawnArray.Add(RunningEnemy);
	}
	
	OnRoundUpdate.Broadcast(WaveNumber);
	
	AmountOfEnemies += int(roundf(AmountOfEnemies * 0.5));
	
	GetWorld()->GetTimerManager().SetTimer(SpawnerTimerHandle, this, &AProjectStriderGameMode::SpawnEnemy, SpawnRate, true, SpawnDelay);
}

void AProjectStriderGameMode::KillEnemies()
{
	// itterate enemies and THEN add points, means that a powerup is still worth grabbing with no enemies present
	
	for (TActorIterator<AEnemy> EnemiesItr(GetWorld()); EnemiesItr; ++EnemiesItr)
	{
		EnemiesItr->EnemyDeath();
	}
	ModifyScore(400);
}

void AProjectStriderGameMode::PU_NukeEnemies(int NukePointsToAdd)
{
	// itterate enemies and THEN add points, means that a nuke is still worth grabbing with no enemies present
	
	for (TActorIterator<AEnemy> EnemiesItr(GetWorld()); EnemiesItr; ++EnemiesItr)
	{
		EnemiesItr->EnemyDeath();
	}
	ModifyScore(NukePointsToAdd);
}

void AProjectStriderGameMode::PU_BloodMoney(int BloodMoneyToAdd)
{
	ModifyScore(BloodMoneyToAdd);
}

void AProjectStriderGameMode::ModifyScore(int Points)
{
	Score += Points;
	//PlayerRef->PlayerHUD->ShowStats(Score, WaveNumber);
	OnPointsUpdate.Broadcast(Score);
	UE_LOG(LogTemp, Warning, TEXT("Player HUD Changed Score: %d"), Score);
}

int AProjectStriderGameMode::GetScore()
{
	return Score;
}

int AProjectStriderGameMode::GetWave()
{
	return WaveNumber;
}
