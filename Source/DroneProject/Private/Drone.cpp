// Fill out your copyright notice in the Description page of Project Settings.


#include "Drone.h"
#include "Kismet/KismetSystemLibrary.h"

// Sets default values
ADrone::ADrone()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;


	DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComponent"));

	RootComponent = DefaultSceneRoot;

	SkeltalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeltalMeshComponent"));

	SkeltalMeshComponent->SetupAttachment(RootComponent);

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
	if (MoveTarget != nullptr)
	{
		DroneMovementComponent->MoveToTarget(MoveTarget, DeltaTime, MinimumKeepDistance);
	}
	Super::Tick(DeltaTime);

}

float ADrone::GetHoveringHeight(const float& DeltaTime)
{
	time += DeltaTime;
	float delta = FMath::Sin(time * Frequency);
	return HoveringDistance * delta;
}


float ADrone::GetInclination(float DealtaTime)
{
	if (FMath::IsNearlyZero(DroneMovementComponent->CurrentSpeed, 0.1))
	{
		return 0;
	}
	float FowardVector = FVector::DotProduct(DroneMovementComponent->Velocity, GetActorForwardVector()) > 0 ? -1 : 1;
	return FowardVector * FMath::Lerp(0, MaxInclination, DroneMovementComponent->CurrentSpeed / DroneMovementComponent->MaxSpeed);
}

AActor* ADrone::SearchEnemy()
{
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(this);

	TArray<class AActor*> OutActors;
	bool is_find = UKismetSystemLibrary::SphereOverlapActors(GetWorld(), GetActorLocation(), SearchRadius, ObjectTypes, EnemyClassFilter, ActorsToIgnore, OutActors);
	if (!is_find || OutActors.Num() == 0)
	{
		return nullptr;
	}
	float MinimumDistance = FLT_MAX;
	AActor* NearestEnemy = nullptr;
	for (AActor* HitActor : OutActors)
	{
		float Distance = FVector::DistSquared(GetActorLocation(), HitActor->GetActorLocation());
		if (Distance < MinimumDistance)
		{
			MinimumDistance = Distance;
			NearestEnemy = HitActor;
		}
	}

	return NearestEnemy;

}

float ADrone::GetDistanceToTarget()
{
	if (MoveTarget == nullptr)
	{
		return 0.0f;
	}
	FVector CurrentLocation = GetActorLocation();
	FVector TargetLocation = MoveTarget->GetActorLocation();
	return FVector::Distance(CurrentLocation, TargetLocation);
}

