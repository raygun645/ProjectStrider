// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ProjectStriderGameMode.generated.h"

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
	
	void ModifyScore(int Points);
	int GetScore();
	int GetWave();
	
	class AProjectStriderCharacter* PlayerRef;
	
private:
	class UNavigationSystemV1* NavArea;
	FVector RandomLocation;
	
	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	TSubclassOf<class AEnemy> Enemy;
	
	FTimerHandle SpawnerTimerHandle;
	
	int AmountOfEnemies; // enemies per wave
	int EnemyMaxAlive; // Max number of live enemies
	
	int EnemiesToSpawn; // amount of enemies to spawn in a wave
	int EnemiesAlive; // amount of enemies alive
	
	int SpawnDelay; // Delay between enemy spawns
	int SpawnRate; // speed at which enemies are spawned
	
	int WaveNumber; // current wave number
	int Score; // PlayerScore
};



