// Fill out your copyright notice in the Description page of Project Settings.


#include "DroneMovementComponent.h"


#include "Kismet/KismetMathLibrary.h"


void UDroneMovementComponent::MoveToTarget(AActor* TargetActor, const float& DeltaTime, const float& MinimumKeepDistance)
{
	const FVector CurrentLocation = UpdatedComponent->GetComponentLocation();
	const FRotator CurrentRotation = UpdatedComponent->GetComponentRotation();
	const FVector TargetLocation = TargetActor->GetActorLocation();
	const FRotator TargetRotation = UKismetMathLibrary::FindLookAtRotation(CurrentLocation, TargetLocation);

	//回転させるのはヨー角だけ
	const FRotator DeltaRotation = FRotator(CurrentRotation.Pitch, TargetRotation.Yaw, CurrentRotation.Roll);

	FHitResult HitResult;
	const float CurrentDistance = FVector::Distance(CurrentLocation, TargetLocation);
	float BrakingDistance = 0.0f;
	if (Deceleration > 0.0f) {
		BrakingDistance = (CurrentSpeed / Deceleration) * BreakingSafeFactor;

	}
	const float BrakeStartDistance = MinimumKeepDistance + BrakingDistance;

	float TargetSpeed = (CurrentDistance < BrakeStartDistance) ? 0.0f : MaxSpeed;

	float Rate = (TargetSpeed > CurrentSpeed) ? Acceleration : Deceleration;

	CurrentSpeed = FMath::FInterpTo(CurrentSpeed, TargetSpeed, DeltaTime, Rate);

	if (FMath::IsNearlyZero(CurrentSpeed, 0.1f)) {
		CurrentSpeed = 0;
	}





	Velocity = DeltaRotation.Vector() * CurrentSpeed;
	const FVector DeltaLocation = Velocity * DeltaTime;
	SafeMoveUpdatedComponent(DeltaLocation, DeltaRotation, true, HitResult);
	if (HitResult.IsValidBlockingHit())
	{
		SlideAlongSurface(DeltaLocation, DeltaTime, HitResult.Normal, HitResult, true);
	}


}
