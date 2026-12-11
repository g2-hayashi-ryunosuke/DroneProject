// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MissileMovementComponent.h"
#include "Components/SphereComponent.h"
#include "Missile.generated.h"

UCLASS()
class DRONEPROJECT_API AMissile : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<USphereComponent> SphereComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UMissileMovementComponent> MissileMovementComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Missile")
	float HormingTransitionAngleDegree = 30.0f;

	// Sets default values for this actor's properties
	AMissile();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//HormingTransitionAngleDegreeよりターゲット方向への角度が小さければtrue
	UFUNCTION(BlueprintPure)
	bool IsTransitionHoming() const;

};
