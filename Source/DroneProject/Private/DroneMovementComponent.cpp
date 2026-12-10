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
	const FRotator YawRotation = FRotator(CurrentRotation.Pitch, TargetRotation.Yaw, CurrentRotation.Roll);

	const FRotator DeltaRotation = FMath::RInterpConstantTo(CurrentRotation, YawRotation, DeltaTime, RotateSpeed);

	FHitResult HitResult;
	const float CurrentDistance = FVector::Dist2D(CurrentLocation, TargetLocation);
	float BrakingDistance = 0.0f;
	if (Deceleration > 0.0f)
	{
		BrakingDistance = (CurrentSpeed / Deceleration) * BreakingSafeFactor;

	}


	if (CurrentDistance > MinimumKeepDistance + BrakingDistance)
	{
		UE_LOG(LogTemp, Log, TEXT("Accel:%f,CurrentSpeed:%f"), Acceleration, CurrentSpeed);
		CurrentSpeed = FMath::FInterpConstantTo(CurrentSpeed, MaxSpeed, DeltaTime, Acceleration);
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("Decel:%f,CurrentSpeed:%f"), Deceleration, CurrentSpeed);
		CurrentSpeed = FMath::FInterpTo(CurrentSpeed, 0.0f, DeltaTime, Deceleration);
	}

	if (FMath::IsNearlyZero(CurrentSpeed, 0.1f))
	{
		CurrentSpeed = 0;
	}

	const FVector ForwardVector = DeltaRotation.Vector().GetSafeNormal2D();
	const FVector TargetVector = (TargetLocation - CurrentLocation).GetSafeNormal2D();

	const float FacingFactor = FMath::Clamp(FVector::DotProduct(ForwardVector, TargetVector), 0.0f, 1.0f);



	Velocity = DeltaRotation.Vector() * (CurrentSpeed * FacingFactor);
	const FVector DeltaLocation = Velocity * DeltaTime;
	SafeMoveUpdatedComponent(DeltaLocation, DeltaRotation, true, HitResult);
	if (HitResult.IsValidBlockingHit())
	{
		SlideAlongSurface(DeltaLocation, DeltaTime, HitResult.Normal, HitResult, true);
	}


}
