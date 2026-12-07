// Fill out your copyright notice in the Description page of Project Settings.


#include "Drone.h"

// Sets default values
ADrone::ADrone()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;


	DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComponent"));

	RootComponent = DefaultSceneRoot;

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));

	StaticMeshComponent->SetupAttachment(RootComponent);

	DroneMovementComponent = CreateDefaultSubobject<UDroneMovementComponent>(TEXT("DroneMovementComponent"));
	DroneMovementComponent->UpdatedComponent = RootComponent;
}

// Called when the game starts or when spawned
void ADrone::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ADrone::Tick(float DeltaTime)
{
	DroneMovementComponent->MoveToTarget(Target, DeltaTime, AttackDistance);
	Super::Tick(DeltaTime);

}

float ADrone::GetHoveringHeight(const float& DeltaTime) {
	time += DeltaTime;
	float delta = FMath::Sin(time * Frequency);
	return HoveringDistance * delta;
}


float ADrone::GetInclination(float DealtaTime) {
	float FowardVector = FVector::DotProduct(DroneMovementComponent->Velocity, GetActorForwardVector()) > 0 ? -1 : 1;
	return FowardVector * FMath::Lerp(0, MaxInclination, DroneMovementComponent->CurrentSpeed / DroneMovementComponent->MaxSpeed);
}

