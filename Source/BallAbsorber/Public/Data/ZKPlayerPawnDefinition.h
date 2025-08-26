// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ZKBallAbsorberTypes.h"
#include "Engine/DataAsset.h"
#include "ZKPlayerPawnDefinition.generated.h"


UCLASS()
class BALLABSORBER_API UZKPlayerPawnDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerData|Attributes")
	FBallAttributes InitialAttributes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerData|Camera")
	float InitialOrthoWidth = 800.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerData|Camera")
	float BaseOrthoWidth = 1000.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerData|Camera")
	float OrthoWidthBySphereRadiusMultiplier = 5.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerData|Camera")
	float OrthoWidthInterpSpeed = 0.75f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerData|Absorption")
	float AbsorptionRangeOffsetMultiplier = 0.25f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerData|Absorption")
	float PlayerAbsorptionStrengthMultiplier = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerData|Absorption")
	float EnemyAbsorptionStrengthMultiplier = 0.3f;
};
