// Fill out your copyright notice in the Description page of Project Settings.


#include "Pawn/ZKEnemyBall.h"

void AZKEnemyBall::SetEnemyLevel(int32 NewLevel)
{
	EnemyLevel = NewLevel;
}

void AZKEnemyBall::BeginPlay()
{
	Super::BeginPlay();
	
	if (!TryAssignDataByLevel(EnemyLevel))
	{
		checkf(false, TEXT("EnemyData do not contains data for Enemy level"));
	}
}

bool AZKEnemyBall::TryAssignDataByLevel(int32 Level)
{
	UZKEnemyPawnDefinition* Data = EnemyData.LoadSynchronous();
	if (const FEnemyBallData* BallData = Data->LevelToEnemyData.Find(EnemyLevel))
	{
		SetAttributeValues(BallData->EnemyAttributes);
		return true;
	}
	return false;
}
