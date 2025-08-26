// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/ZKBallAbsorberTypes.h"
#include "GameFramework/Pawn.h"
#include "ZKBallBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAttributeValuesChangedSignature, const FBallAttributes&, OldAttributes, const FBallAttributes&, NewAttributes);

UCLASS()
class BALLABSORBER_API AZKBallBase : public APawn
{
	GENERATED_BODY()

public:
	AZKBallBase();

	UPROPERTY(BlueprintAssignable, Category = "Ball Attributes")
	FOnAttributeValuesChangedSignature OnAttributeValuesChanged;
	
	UFUNCTION(BlueprintCallable, Category="Ball Attributes")
	void SetAttributeValues (const FBallAttributes Attributes);

	UFUNCTION(BlueprintCallable, Category="Ball Attributes")
	void AddAttributeValues (const FBallAttributes Attributes);

	UFUNCTION(BlueprintCallable, Category="Ball Attributes")
	FBallAttributes GetAttributeValues() const;

	UFUNCTION(BlueprintCallable, Category="Ball")
	void AddForceBasedOnSpeedAttribute(const FVector Direction, const float ForceMultiplier = 1.f) const;

	UFUNCTION(BlueprintCallable, Category="Ball")
	float GetCollisionSphereRadius() const;

	UFUNCTION(BlueprintCallable, Category="Ball")
	void SetLockZTranslation(bool bLock);
	
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USphereComponent* CollisionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	class UPaperSpriteComponent* PaperSprite;

private:
	FBallAttributes CurrentAttributes;
};
