// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/ZKEnemySpawner.h"

#include "FunctionLibrary/ZKCommonFunctionLibrary.h"
#include "Game/ZKGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Pawn/ZKEnemyBall.h"


AZKEnemySpawner::AZKEnemySpawner()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AZKEnemySpawner::SpawnEnemies()
{
	if (!GameRules)
	{
		return;
	}
	if (UZKGameInstance* GameInstance = Cast<UZKGameInstance>(GetGameInstance()))
	{
		int32 EnemiesToAbsorb = 0;
		FSpawnerEnemyDifficultyData SpawnerData = GameRules->SpawnerDifficultyData[0];
		for (const FSpawnerEnemyDifficultyData& Data : GameRules->SpawnerDifficultyData)
		{
			if (Data.DifficultyTag.MatchesTagExact(GameInstance->GetDifficultyTag()))
			{
				SpawnerData = Data;
				break;
			}
		}

		for (const FSpawnerEnemyGroup& EnemyGroup : SpawnerData.EnemyGroups)
		{
			for (const FSpawnerEnemyType& EnemyType : EnemyGroup.EnemyTypes)
			{
				TSubclassOf<AZKEnemyBall> EnemyClass = EnemyType.EnemyClass.LoadSynchronous();
				for (const FSpawnerEnemyLevelVariations& LevelVariaton : EnemyType.LevelVariations)
				{
					for (int i = 0; i < LevelVariaton.SpawnCount; i++)
					{
						float SpawnRadius = FMath::RandRange(EnemyGroup.SpawnRadiusRandomRange.GetLowerBoundValue(), EnemyGroup.SpawnRadiusRandomRange.GetUpperBoundValue());
						FVector SpawnLocation = UZKCommonFunctionLibrary::GetRandomPointOnCircle(GetActorLocation(), SpawnRadius);
						FTransform SpawnTransform(FRotator::ZeroRotator, SpawnLocation);
						AZKEnemyBall* NewEnemy = Cast<AZKEnemyBall>(UGameplayStatics::BeginDeferredActorSpawnFromClass(this, EnemyClass, SpawnTransform, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn));
						if (NewEnemy)
						{
							NewEnemy->SetEnemyLevel(LevelVariaton.EnemyLevel);
							UGameplayStatics::FinishSpawningActor(NewEnemy, SpawnTransform);
							if (!SpawnerData.bPurpleBallsAbsorptionRequired && !Cast<AZKEnemyBall>(EnemyClass->GetDefaultObject())->bCountToWinCondition)
							{
								continue;
							}
							EnemiesToAbsorb++;
						}
					}
				}
			}
		}
		GameInstance->bPurpleBallsRequireToWin = SpawnerData.bPurpleBallsAbsorptionRequired;
		GameInstance->OnAllEnemiesSpawned.Broadcast(EnemiesToAbsorb);
	}
}
