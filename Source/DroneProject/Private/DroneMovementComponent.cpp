// Fill out your copyright notice in the Description page of Project Settings.


#include "DroneMovementComponent.h"


#include "Kismet/KismetMathLibrary.h"


void UDroneMovementComponent::MoveToTarget(AActor* TargetActor,const float& DeltaTime,const float& MinimumKeepDistance)
{
	const FVector CurrentLocation = UpdatedComponent->GetComponentLocation();
	const FVector TargetLocation = TargetActor->GetActorLocation();

	const float CurrentDistance = FVector::Distance(CurrentLocation, TargetLocation);
	float BreakingDistance = 0.0f;
	if (Deceleration > 0.0f) {
		BreakingDistance = (CurrentSpeed / Deceleration) * BreakingSafeFactor;

	}
	const float BrakeStartDistance = MinimumKeepDistance + BreakingDistance;

	float TargetSpeed = (CurrentDistance > BrakeStartDistance) ? MaxSpeed : 0.0f;

	float Rate = (TargetSpeed > CurrentSpeed) ? Acceleration : Deceleration;

	CurrentSpeed = FMath::FInterpTo(CurrentSpeed, TargetSpeed, DeltaTime, Rate);

	if (FMath::IsNearlyZero(CurrentSpeed, 0.1f)) {
		CurrentSpeed = 0;
	}


	const FRotator CurrentRotation = UpdatedComponent->GetComponentRotation();
	const FRotator TargetRotation =  UKismetMathLibrary::FindLookAtRotation(CurrentLocation,TargetLocation);
	//回転させるのはヨー角だけ
	const FRotator DeltaRotation = FRotator(CurrentRotation.Pitch,TargetRotation.Yaw,CurrentRotation.Roll);
	FHitResult HitResult;
    Velocity = DeltaRotation.Vector() * CurrentSpeed;
	const FVector DeltaLocation = Velocity * DeltaTime;
	SafeMoveUpdatedComponent(DeltaLocation,DeltaRotation,true,HitResult);
	if (HitResult.IsValidBlockingHit())
	{
		SlideAlongSurface(DeltaLocation,DeltaTime,HitResult.Normal,HitResult,true);
	}
	
	
}
