// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/MovementComponent.h"
#include "DroneMovementComponent.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, ClassGroup=Movement, meta=(BlueprintSpawnableComponent))
class DRONEPROJECT_API UDroneMovementComponent : public UFloatingPawnMovement
{
	GENERATED_BODY()

	public:
		UPROPERTY(VisibleAnywhere)
		float CurrentSpeed;

		UFUNCTION(BlueprintCallable)
		/**
		* 指定ターゲットを追跡する
		*/
		void MoveToTarget(AActor* TargetActor,const float& DeltaTime, const float& MinimumKeepDistance);

private:
	const float BreakingSafeFactor = 1.2f;
};
