// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/ZKGameInstance.h"

FGameplayTag UZKGameInstance::GetDifficultyTag() const
{
	return DifficultyTag;
}

void UZKGameInstance::SetDifficultyTag(FGameplayTag InDifficultyTag)
{
	DifficultyTag = InDifficultyTag;
}