// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ZKBallAbsorberTypes.h"
#include "Engine/DataAsset.h"
#include "ZKEnemyPawnDefinition.generated.h"

USTRUCT(BlueprintType)
struct FEnemyBallData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="EnemyData")
	FBallAttributes EnemyAttributes;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="EnemyData")
	FBallAttributes PlayerAbsorptionAttributeValues;
};

UCLASS()
class BALLABSORBER_API UZKEnemyPawnDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "EnemyData")
	TMap<int32, FEnemyBallData> LevelToEnemyData;
};
