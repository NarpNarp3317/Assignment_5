// Fill out your copyright notice in the Description page of Project Settings.


#include "Test_Actor.h"

// Sets default values
ATest_Actor::ATest_Actor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	this->_currentLocation = { 0,0 };
	this->_max_movement = 2;
	this->_probability = 50;//50% porbability of triggering event
	this->_trigger_count = 0;
	this->_coord_record = {};//starts with empty
}

// Called when the game starts or when spawned
void ATest_Actor::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Error, TEXT("Start Movement"));

	for (int32 i = 0; i <10; i++)
	{		
		MoveTheGrid();
		_coord_record.Add(_currentLocation);// in Tarray, add is push_back
	}
	// after the movement is done

	UE_LOG(LogTemp, Error, TEXT("End of Movement"));

	UE_LOG(LogTemp, Warning, TEXT("SpecialEvent count: %d"), _trigger_count);

	for (int32 i = 0; i < 10; i++)//print out all the coords
	{
		const FVector2D& coord = _coord_record[i];
		UE_LOG(LogTemp, Display, TEXT("%d. Coord Update--> X: %0.f / Y: %0.f"), i, coord.X, coord.Y);
	}
	UE_LOG(LogTemp, Error, TEXT("fin"));
}

// Called every frame
void ATest_Actor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ATest_Actor::MoveTheGrid()
{
	FVector2D newdirection = {0,0};
	
	newdirection.X = FMath::RandRange(-2, 2);// first get x direction
	/*
	if (abs(newdirection.X) < _max_movement)// if x direction used up all the movement distances
	{
		int32 newrange = abs(newdirection.X);//cause it could be negative and it needs to be positive to be used for FMath::RandRange
		newdirection.Y= FMath::RandRange(-newrange, newrange);
	}
	else
	{
		newdirection.Y = 0;
	}
	*/
	int32 Y_range = _max_movement - abs(newdirection.X);// get leftover movement to set range for Y movement
	newdirection.Y = FMath::RandRange(-Y_range, Y_range);

	_currentLocation += newdirection;

	TriggerEventWithProbability();

	UE_LOG(LogTemp, Display, TEXT("Moved Distance: %f"), GetDistance(newdirection));//print out distance on every movement
}

void ATest_Actor::TriggerEventWithProbability()
{
	int32 random_value = FMath::RandRange(0, 100);// from 0 to 100
	if (random_value <= _probability)
	{
		// special event triggered
		UE_LOG(LogTemp, Error, TEXT("Special event triggered!"));
		_trigger_count++;//increment trigger count
	}
}

float ATest_Actor::GetDistance(FVector2D direction)
{
	// direction.Size()
	//FVector::Dist2D({ 0,0 }, direction);// this is for 3d!
	//FVector2D::Distance({ 0,0 }, direction);
	//return FMath::Sqrt(pow(direction.X, 2) + pow(direction.Y, 2));

	return FVector2D::Distance({ 0,0 }, direction);
}

