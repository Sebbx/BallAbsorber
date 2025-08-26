// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ZKCommonFunctionLibrary.generated.h"

/**
 * 
 */
UCLASS()
class BALLABSORBER_API UZKCommonFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

	public:
	UFUNCTION(BlueprintCallable, Category="Common")
	static void DeprojectMouseToWorldForPlayer(APlayerController* PlayerController, FVector& OutLocation, FVector& OutDirection, bool bUseCustomHeight = false, float CustomHeight = 0.f);

	UFUNCTION(BlueprintCallable, Category="Common")
	static bool IsLocationOnScreenWithRadius(APlayerController* PlayerController, const FVector& Location, const float ActorRadius);

	UFUNCTION(BlueprintCallable, Category="Common")
	static FVector GetRandomPointOnCircle(const FVector Origin, float Radius);
};
