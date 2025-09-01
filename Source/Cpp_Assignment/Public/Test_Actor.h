// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Test_Actor.generated.h"

UCLASS()
class CPP_ASSIGNMENT_API ATest_Actor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATest_Actor();

protected:
	FVector2D _currentLocation;
	float _probability;
	int32 _max_movement;// the max movement by x,y coord ==2
	int32 _trigger_count;
	TArray<FVector2D> _coord_record;// record coords


	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void MoveTheGrid();

	void TriggerEventWithProbability();
	
	float GetDistance(FVector2D direction);

};
