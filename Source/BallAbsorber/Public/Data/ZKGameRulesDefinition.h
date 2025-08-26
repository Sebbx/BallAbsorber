// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "ZKGameRulesDefinition.generated.h"

class AZKEnemyBall;

USTRUCT(BlueprintType)
struct FSpawnerEnemyLevelVariations
{
	GENERATED_BODY()

	UPROPERTY (EditAnywhere, BlueprintReadWrite, meta=(ClampMin="1", UIMin="1"), Category="GameRules|SpawnData|LevelVariations")
	int32 EnemyLevel = 1;

	UPROPERTY (EditAnywhere, BlueprintReadWrite, meta=(ClampMin="1", UIMin="1"), Category="GameRules|SpawnData|LevelVariations")
	int32 SpawnCount = 1;
};

USTRUCT (BlueprintType)
struct FSpawnerEnemyType
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="GameRules|SpawnData|EnemyType")
	TSoftClassPtr<AZKEnemyBall> EnemyClass = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="GameRules|SpawnData|EnemyType")
	TArray<FSpawnerEnemyLevelVariations> LevelVariations;
};

USTRUCT (BlueprintType)
struct FSpawnerEnemyGroup
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="GameRules|SpawnData|EnemyGroup")
	FFloatRange SpawnRadiusRandomRange;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="GameRules|SpawnData|EnemyGroup")
	TArray<FSpawnerEnemyType> EnemyTypes;
};

USTRUCT(BlueprintType)
struct FSpawnerEnemyDifficultyData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(Categories="Game.Difficulty"), Category="GameRules|SpawnData|EnemyDifficultyData")
	FGameplayTag DifficultyTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="GameRules|SpawnData|EnemyDifficultyData")
	TArray<FSpawnerEnemyGroup> EnemyGroups;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ToolTip="If true, the player must absorb purple balls to win the game"), Category="GameRules|SpawnData|EnemyDifficultyData")
	bool bPurpleBallsAbsorptionRequired = false; 
};

UCLASS(BlueprintType)
class BALLABSORBER_API UZKGameRulesDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	//TODO radius per difficulty level
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="GameRules")
	float ArenaRadius = 1000.f;

	//TODO Consider changing array to single data, but with multipliers for every difficulty level
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="GameRules")
	TArray<FSpawnerEnemyDifficultyData> SpawnerDifficultyData;

private:
	virtual void PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent) override;

	TWeakObjectPtr<AActor> CachedArenaBoundsActor;
};
