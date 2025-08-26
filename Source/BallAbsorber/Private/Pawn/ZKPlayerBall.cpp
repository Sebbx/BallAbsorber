// Fill out your copyright notice in the Description page of Project Settings.


#include "Pawn/ZKPlayerBall.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Data/ZKPlayerPawnDefinition.h"
#include "FunctionLibrary/ZKCommonFunctionLibrary.h"


void AZKPlayerBall::BeginPlay()
{
	Super::BeginPlay();
	GetPlayerControllerReference()->SetShowMouseCursor(true);

	//Fires even if soft ptr is valid, idk why
	//check(PlayerData.IsNull())
	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetPlayerControllerReference()->GetLocalPlayer()))
	{
		if (PlayerInputMappingContext)
		{
			Subsystem->AddMappingContext(PlayerInputMappingContext, 0);
		}
	}
	const UZKPlayerPawnDefinition* Data = PlayerData.LoadSynchronous();
	SetAttributeValues(Data->InitialAttributes);
}

void AZKPlayerBall::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (ClickToMoveAction)
		{
			EnhancedInputComponent->BindAction(ClickToMoveAction, ETriggerEvent::Triggered, this, &AZKPlayerBall::ClickToMove);
		}
	}
}

void AZKPlayerBall::ClickToMove(const struct FInputActionValue& Value)
{
	FVector OutDirection, OutLocation;
	UZKCommonFunctionLibrary::DeprojectMouseToWorldForPlayer(GetPlayerControllerReference(), OutLocation, OutDirection);
	AddForceBasedOnSpeedAttribute(OutDirection, 1.f);
}

APlayerController* AZKPlayerBall::GetPlayerControllerReference()
{
	if (!PlayerController)
	{
		PlayerController = Cast<APlayerController>(GetController());
	}
	return PlayerController;
}
