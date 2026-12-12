// Fill out your copyright notice in the Description page of Project Settings.


#include "MissileMovementComponent.h"


FVector UMissileMovementComponent::ComputeHomingAcceleration(const FVector& InVelocity, float DeltaTime) const
{
	if (!HomingTargetComponent.IsValid())
	{
		return Super::ComputeHomingAcceleration(InVelocity, DeltaTime);
	}

	const USceneComponent* TargetComponent = HomingTargetComponent.Get();
	const FVector MissleLocation = UpdatedComponent ? UpdatedComponent->GetComponentLocation() : FVector::ZeroVector;
	const FVector RelativeLocation = TargetComponent->GetComponentLocation() - MissleLocation; //LOS
	float SquaredTargetDistance = RelativeLocation.SizeSquared();

	if (FMath::IsNearlyZero(SquaredTargetDistance, 0.1f))
	{
		return FVector::ZeroVector;
	}

	const FVector RelativeVelocity = TargetComponent->GetComponentVelocity() - InVelocity;
	const float TargetDistance = FMath::Sqrt(SquaredTargetDistance);

	const float ClosingVelocity = -FVector::DotProduct(RelativeLocation, RelativeVelocity) / TargetDistance;
	const float EffectiveClosingVelocity = FMath::Max(ClosingVelocity, InVelocity.Size() * 0.5f);


	//LOSからの角速度(回転軸と速度の意味合い）
	const FVector Omega = FVector::CrossProduct(RelativeLocation, RelativeVelocity) / SquaredTargetDistance;

	//最終的な横速度
	const FVector AccelDirection = FVector::CrossProduct(Omega, InVelocity.GetSafeNormal());

	const FVector CommandedAccel = NavigationGain * EffectiveClosingVelocity * AccelDirection;
	return CommandedAccel.GetClampedToMaxSize(HomingAccelerationMagnitude);
}


void UMissileMovementComponent::PitchOver(float DeltaTime)
{
	const USceneComponent* TargetComponent = HomingTargetComponent.Get();
	const FVector TargetLocation = TargetComponent->GetComponentLocation();
	const FVector CurrentLocation = UpdatedComponent->GetComponentLocation();
	const FVector TargetDirection = TargetComponent->GetComponentLocation() - UpdatedComponent->GetComponentLocation();
	const FVector CurrentDirection = Velocity.GetSafeNormal();
	const FVector NewDirection = FMath::VInterpNormalRotationTo(CurrentDirection, TargetDirection, DeltaTime, PithOverRateDegree);
	Velocity = NewDirection * Velocity.Size();
}