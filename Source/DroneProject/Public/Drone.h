// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "DroneMovementComponent.h"
#include "Drone.generated.h"

class UDroneMovementComponent;


UCLASS()
class DRONEPROJECT_API ADrone : public APawn
{
	GENERATED_BODY()

public:

	UPROPERTY(Transient, BlueprintReadOnly)
	TObjectPtr<USceneComponent> DefaultSceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<USkeletalMeshComponent> SkeltalMeshComponent;



	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UDroneMovementComponent> DroneMovementComponent;

	UPROPERTY(EditAnywhere, Category = "Drone")
	TObjectPtr<AActor> MoveTarget;

	UPROPERTY(BlueprintReadOnly, Category = "Drone")
	float MinimumKeepDistance;



	UPROPERTY(EditAnywhere, Category = "Drone")
	float HoveringDistance;

	UPROPERTY(EditAnywhere, Category = "Drone")
	float Frequency;

	UPROPERTY(EditAnywhere, Category = "Drone")
	float MaxInclination;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone Search")
	TSubclassOf<AActor> EnemyClassFilter;

	UPROPERTY(EditAnywhere, Category = "Drone Search")
	float SearchRadius;



	// Sets default values for this actor's properties
	ADrone();


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	void SetTarget(AActor* InTarget = nullptr)
	{
		MoveTarget = InTarget;
	}


	UFUNCTION(BlueprintPure)
	float GetSearchRadius() const { return SearchRadius; }

	UFUNCTION(BlueprintPure)
	float GetMinimumKeepDistance() const { return MinimumKeepDistance; }

	UFUNCTION(BlueprintCallable)
	void SetMinimumKeepDistance(float inMinimumKeepDistance = 0.0f)
	{
		MinimumKeepDistance = inMinimumKeepDistance;
	}



	UFUNCTION(BlueprintPure)
	AActor* GetMoveTarget() const { return MoveTarget; }

	/**
	* ホバリングの上下移動
	*/
	UFUNCTION(BluePrintPure)
	float GetHoveringHeight(const float& DeltaTime);

	/**
	* 移動中の傾き
	*/
	UFUNCTION(BlueprintPure)
	float GetInclination(float DeltaTime);

	/**
	* 周囲の敵を索敵
	*/
	UFUNCTION(BlueprintCallable)
	AActor* SearchEnemy();

	/**
	* ターゲットとの距離を取得
	*/
	UFUNCTION(BlueprintPure)
	float GetDistanceToTarget();


private:
	float time;
};

