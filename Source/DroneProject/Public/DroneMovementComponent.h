// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/MovementComponent.h"
#include "DroneMovementComponent.generated.h"

/**
 *
 */
UCLASS(Blueprintable, ClassGroup = Movement, meta = (BlueprintSpawnableComponent))
class DRONEPROJECT_API UDroneMovementComponent : public UFloatingPawnMovement
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Category = "Drone Movement")
	float CurrentSpeed = 0.0f;

	UPROPERTY(EditAnywhere, Category = "Drone Movement")
	float RotateSpeed = 5.0f;

	UFUNCTION(BlueprintCallable)
	/**
	* 指定ターゲットを追跡する
	*/
	void MoveToTarget(AActor* TargetActor, const float& DeltaTime, const float& MinimumKeepDistance);

	/**
	* 現在の速度を取得する
	*
	*/
	UFUNCTION(BlueprintPure)
	const float GetCurrentSpeed() { return CurrentSpeed; }
private:
	const float BreakingSafeFactor = 1.5f;
};
