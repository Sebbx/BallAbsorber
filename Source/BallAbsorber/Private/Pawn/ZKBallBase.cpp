// Fill out your copyright notice in the Description page of Project Settings.

#include "Pawn/ZKBallBase.h"
#include "PaperSpriteComponent.h"
#include "BallAbsorber/BallAbsorber.h"
#include "Components/SphereComponent.h"


AZKBallBase::AZKBallBase()
{
	PrimaryActorTick.bCanEverTick = true;
	
	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	SetRootComponent(CollisionSphere);

	CollisionSphere->SetCollisionProfileName("Pawn");
	CollisionSphere->SetSimulatePhysics(true);
	CollisionSphere->SetLinearDamping(BALL_PHYSICS_LINEAR_DAMPING);
	CollisionSphere->SetEnableGravity(false);
	
	CollisionSphere->SetConstraintMode(EDOFMode::SixDOF);
	CollisionSphere->BodyInstance.bLockXRotation = true;
	CollisionSphere->BodyInstance.bLockYRotation = true;
	CollisionSphere->BodyInstance.bLockZRotation = true;
	SetLockZTranslation(true);
	
	PaperSprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("PaperSprite"));
	PaperSprite->SetupAttachment(CollisionSphere);
	PaperSprite->SetRelativeRotation(FRotator(0.0f, 0.0f, 90.0f));
}

void AZKBallBase::SetLockZTranslation(const bool bLock)
{
	CollisionSphere->BodyInstance.bLockZTranslation = bLock;
	CollisionSphere->RecreatePhysicsState();
}

void AZKBallBase::AddForceBasedOnSpeedAttribute(const FVector Direction, const float ForceMultiplier) const
{
	FVector Force = FVector(Direction.X, Direction.Y, 0.f);
	Force = Force * GetWorld()->GetDeltaSeconds() * BALL_PHYSICS_FORCE_MULTIPLIER * ForceMultiplier*GetAttributeValues().Speed;
	CollisionSphere->AddForce(Force);
}

float AZKBallBase::GetCollisionSphereRadius() const
{
	return CollisionSphere->GetUnscaledSphereRadius();
}

void AZKBallBase::SetAttributeValues(const FBallAttributes Attributes)
{
	const FBallAttributes OldAttributes = CurrentAttributes;
	CurrentAttributes = Attributes;

	CollisionSphere->SetSphereRadius(CurrentAttributes.Strength * BALL_TRANSFORM_SPHERE_RADIUS_MULTIPLIER);
	CollisionSphere->SetMassOverrideInKg(NAME_None, CurrentAttributes.Strength * BALL_PHYSICS_MASS_MULTIPLIER, true);
	
	const float Scale = CurrentAttributes.Strength * BALL_TRANSFORM_SPRITE_SCALE_MULTIPLIER;
	PaperSprite->SetRelativeScale3D(FVector(Scale, Scale, Scale));
	
	OnAttributeValuesChanged.Broadcast(OldAttributes, CurrentAttributes);
}

void AZKBallBase::AddAttributeValues(FBallAttributes Attributes)
{
	FBallAttributes NewAttributes = CurrentAttributes;
	NewAttributes.Speed += Attributes.Speed;
	NewAttributes.Strength += Attributes.Strength;
	SetAttributeValues(NewAttributes);
}

FBallAttributes AZKBallBase::GetAttributeValues() const
{
	return CurrentAttributes;
}

