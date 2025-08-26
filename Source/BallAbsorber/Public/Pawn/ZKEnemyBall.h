// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ZKBallBase.h"
#include "Data/ZKEnemyPawnDefinition.h"
#include "ZKEnemyBall.generated.h"

UCLASS()
class BALLABSORBER_API AZKEnemyBall : public AZKBallBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "EnemyData")
	TSoftObjectPtr<UZKEnemyPawnDefinition> EnemyData;

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "EnemyData")
	void GetEnemyData(FBallAttributes& OutEnemyAttributes, FBallAttributes& OutPlayerAbsorptionAttributeValues);

	void SetEnemyLevel(int32 NewLevel);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="WinCondition")
	bool bCountToWinCondition = true;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ExposeOnSpawn = "true"), meta=(ClampMin="1", UIMin="1"), Category="EnemyData")
	int32 EnemyLevel = 1;

private:
	bool TryAssignDataByLevel(int32 Level);
};
