// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/GameInstance.h"
#include "ZKGameInstance.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAllEnemiesSpawnedSignature, int32, EnemiesToAbsorb);

UCLASS()
class BALLABSORBER_API UZKGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="GameInstance")
	FGameplayTag GetDifficultyTag() const;

	UFUNCTION(BlueprintCallable, Category="GameInstance", meta=(Categories="Game.Difficulty"))
	void SetDifficultyTag(FGameplayTag InDifficultyTag);

	UPROPERTY(BlueprintAssignable, Category = "GameInstance")
	FOnAllEnemiesSpawnedSignature OnAllEnemiesSpawned;

	UPROPERTY(BlueprintReadOnly, Category="GameInstance")
	bool bPurpleBallsRequireToWin = true;

private:
	FGameplayTag DifficultyTag;
};
