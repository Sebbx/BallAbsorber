// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ZKBallBase.h"
#include "Data/ZKPlayerPawnDefinition.h"
#include "ZKPlayerBall.generated.h"


UCLASS()
class BALLABSORBER_API AZKPlayerBall : public AZKBallBase
{
	GENERATED_BODY()

public:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	APlayerController* GetPlayerControllerReference();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PlayerData")
	TSoftObjectPtr<UZKPlayerPawnDefinition> PlayerData;
	
protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputMappingContext* PlayerInputMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* ClickToMoveAction;

private:
	void ClickToMove(const struct FInputActionValue& Value);
	
	APlayerController* PlayerController = nullptr;

	
};
