// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ProjectStriderGameMode.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRoundUpdate, int, NewRoundNumber);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPointsUpdate, int, NewNumberOfPoints);

UCLASS(minimalapi)
class AProjectStriderGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AProjectStriderGameMode();
	
	void BeginPlay() override;
	
	UFUNCTION()
	void SpawnEnemy();
	
	UFUNCTION()
	void EnemyDied();
	
	UFUNCTION()
	void StartWave();
	
	UFUNCTION()
	void KillEnemies();
	
	UFUNCTION() // PU stands for PowerUp
	void PU_NukeEnemies(int NukePointsToAdd);
	
	UFUNCTION()
	void PU_BloodMoney(int BloodMoneyToAdd);
	
	void ModifyScore(int Points);
	int GetScore();
	int GetWave();
	
	class AProjectStriderCharacter* PlayerRef;
	
	UPROPERTY(BlueprintAssignable)
	FOnPointsUpdate OnPointsUpdate;
	UPROPERTY(BlueprintAssignable)
	FOnRoundUpdate OnRoundUpdate;
	
private:
	class UNavigationSystemV1* NavArea;
	FVector RandomLocation;
	
	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	TSubclassOf<class AEnemy> WalkingEnemy;
	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	TSubclassOf<class AEnemy> RunningEnemy;
	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	TArray<TSubclassOf<class AEnemy>> EnemySpawnArray;
	
	FTimerHandle SpawnerTimerHandle;
	
	int AmountOfEnemies; // enemies per wave
	int EnemyMaxAlive; // Max number of live enemies
	
	int EnemiesToSpawn; // amount of enemies to spawn in a wave
	int EnemiesAlive; // amount of enemies alive
	
	int SpawnDelay; // Delay between enemy spawns
	int SpawnRate; // speed at which enemies are spawned
	
	UPROPERTY(BlueprintReadOnly, meta=( AllowPrivateAccess=true))
	int WaveNumber; // current wave number
	UPROPERTY(BlueprintReadOnly, meta=( AllowPrivateAccess=true))
	int Score; // PlayerScore
};



