// Fill out your copyright notice in the Description page of Project Settings.


#include "Missile.h"

// Sets default values
AMissile::AMissile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;


	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	SphereComponent->InitSphereRadius(5.0f);

	SphereComponent->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	SphereComponent->SetNotifyRigidBodyCollision(true);
	RootComponent = SphereComponent;

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetRelativeRotation(FRotator(90.0f, 0.0f, 0.0f));
	StaticMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	StaticMeshComponent->SetupAttachment(RootComponent);

	MissileMovementComponent = CreateDefaultSubobject<UMissileMovementComponent>(TEXT("MissileMovementComponent"));
	MissileMovementComponent->UpdatedComponent = RootComponent;
}

// Called when the game starts or when spawned
void AMissile::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void AMissile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

bool AMissile::IsTransitionHoming() const
{
	if (!MissileMovementComponent || !MissileMovementComponent->HomingTargetComponent.IsValid())
	{
		return false;
	}
	const FVector TargetDirection = (MissileMovementComponent->HomingTargetComponent->GetComponentLocation() - GetActorLocation()).GetSafeNormal();
	const FVector CurrentDirection = MissileMovementComponent->Velocity.GetSafeNormal();

	const float Dot = FVector::DotProduct(TargetDirection, CurrentDirection);
	return Dot >= FMath::Cos(FMath::DegreesToRadians(HormingTransitionAngleDegree));
}

