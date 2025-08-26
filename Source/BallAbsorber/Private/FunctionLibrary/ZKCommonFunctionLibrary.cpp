// Fill out your copyright notice in the Description page of Project Settings.


#include "BallAbsorber/Public/FunctionLibrary/ZKCommonFunctionLibrary.h"

void UZKCommonFunctionLibrary::DeprojectMouseToWorldForPlayer(APlayerController* PlayerController, FVector& OutLocation, FVector& OutDirection, bool bUseCustomHeight, float CustomHeight)
{
	if (!PlayerController || !PlayerController->GetPawn())
	{
		return;
	}

	float MouseX, MouseY;
	PlayerController->GetMousePosition(MouseX, MouseY);

	FVector WorldPosition, WorldDirection;
	PlayerController->DeprojectScreenPositionToWorld(MouseX, MouseY, WorldPosition, WorldDirection);

	const float TargetHeight = bUseCustomHeight ? CustomHeight : PlayerController->GetPawn()->GetActorLocation().Z;
	const float T = (TargetHeight - WorldPosition.Z) / WorldDirection.Z;
	OutLocation = WorldPosition + (WorldDirection * T);
	OutDirection = FRotationMatrix::MakeFromX(OutLocation - PlayerController->GetPawn()->GetActorLocation()).Rotator().Vector();
}

bool UZKCommonFunctionLibrary::IsLocationOnScreenWithRadius(APlayerController* PlayerController, const FVector& Location, const float ActorRadius)
{
	if (!PlayerController || !PlayerController->PlayerCameraManager)
	{
		return false;
	}

	FVector2D ScreenCenter;
	if (!PlayerController->ProjectWorldLocationToScreen(Location, ScreenCenter, true))
	{
		return false;
	}
	
	int32 ViewportX, ViewportY;
	PlayerController->GetViewportSize(ViewportX, ViewportY);
	
	if (ActorRadius <= 0)
	{
		return ScreenCenter.X >= 0 && ScreenCenter.X <= ViewportX &&  ScreenCenter.Y >= 0 && ScreenCenter.Y <= ViewportY;
	}

	const FMinimalViewInfo& POV = PlayerController->PlayerCameraManager->GetCameraCacheView();
	if (POV.OrthoWidth <= KINDA_SMALL_NUMBER)
	{
		return false;
	}

	const float PixelRadius = ActorRadius * .5f * (static_cast<float>(ViewportX) / POV.OrthoWidth);
	
	return ScreenCenter.X >= -PixelRadius && ScreenCenter.X <= ViewportX + PixelRadius &&  ScreenCenter.Y >= -PixelRadius && ScreenCenter.Y <= ViewportY + PixelRadius;
}

FVector UZKCommonFunctionLibrary::GetRandomPointOnCircle(const FVector Origin, float Radius)
{
	const float AngleRad = FMath::DegreesToRadians(FMath::FRandRange(0.f, 360.f));
	const FVector Offset = FVector(FMath::Cos(AngleRad) * Radius, FMath::Sin(AngleRad) * Radius, 0.f);
	return Origin + Offset;
}
