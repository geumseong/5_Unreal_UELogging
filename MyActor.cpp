// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

float totalDistance = 0.f;
int eventCount = 0;
// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	FVector2D prevLoc(0.f, 0.f);
	FVector2D currentLoc(0.f, 0.f);
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("Hello, World!"));

	UE_LOG(LogTemp, Warning, TEXT("Current Coordinate: (%f, %f)"), currentLoc.X, currentLoc.Y);

	for (int i = 0; i < 10; i++)
	{
		prevLoc = currentLoc;
		currentLoc.X += Step();
		currentLoc.Y += Step();
		UE_LOG(LogTemp, Warning, TEXT("Current Coordinate: (%f, %f)"), currentLoc.X, currentLoc.Y);
		TriggerEventByHalfPercent(prevLoc, currentLoc);
	}

	UE_LOG(LogTemp, Warning, TEXT("Total Distance Travelled: %f, Total Number of Events: %d"), totalDistance, eventCount);
}

int AMyActor::Step()
{
	return FMath::RandRange(-1, 1);
}

void AMyActor::TriggerEventByHalfPercent(FVector2D prev, FVector2D current)
{
	float travelDistance;
	travelDistance = FMath::Sqrt(FMath::Pow(current.X - prev.X, 2) + FMath::Pow(current.Y - prev.Y, 2));
	totalDistance += travelDistance;
	if (FMath::RandRange(0, 1) == 1)
	{
		UE_LOG(LogTemp, Warning, TEXT("Event Triggered!"));
		eventCount++;
		UE_LOG(LogTemp, Warning, TEXT("Travelled Distance: %f"), travelDistance);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Event was NOT Triggered"));
	}
	UE_LOG(LogTemp, Warning, TEXT(""));
}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

