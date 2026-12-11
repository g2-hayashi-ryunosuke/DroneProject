// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "MissileMovementComponent.generated.h"

/**
 *
 */
UCLASS(Blueprintable, ClassGroup = Movement, meta = (BlueprintSpawnableComponent))
class DRONEPROJECT_API UMissileMovementComponent : public UProjectileMovementComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Homing", meta = (ClampMin = "1.0", ClampMax = "10.0"))
	float NavigationGain = 3.0f;


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Homing")
	float PithOverRateDegree = 180.0f;

	//比例航法によるホーミング
	virtual FVector ComputeHomingAcceleration(const FVector& InVelocity, float DeltaTime) const override;

	//ピッチオーバー
	UFUNCTION(BlueprintCallable)
	void PitchOver(float DeltaTime);

};
