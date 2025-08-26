// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/ZKGameRulesDefinition.h"
#include "GameFramework/Actor.h"
#include "ZKEnemySpawner.generated.h"

UCLASS()
class BALLABSORBER_API AZKEnemySpawner : public AActor
{
	GENERATED_BODY()

public:
	AZKEnemySpawner();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner")
	TObjectPtr<UZKGameRulesDefinition> GameRules;

	UFUNCTION(BlueprintCallable, Category = "Spawner")
	void SpawnEnemies();
};
