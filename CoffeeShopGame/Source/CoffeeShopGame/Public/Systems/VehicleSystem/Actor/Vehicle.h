// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TrackSplineComponent.h"

#include "Vehicle.generated.h"

class AVehicleManager;
struct FVehicleSpawnData;

UCLASS()
class COFFEESHOPGAME_API AVehicle : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AVehicle();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void Activate(UTrackSplineComponent* InFollowingPath);
	void Deactivate();

	virtual void Update(float DeltaTime);

	bool HasFinished();
	bool IsTurning();
	float DistanceToNextPoint();

	void Setup(AVehicleManager* InManager, FVehicleSpawnData VehicleSpawnData);
	UStaticMeshComponent* GetMeshComp() { return MeshComp; };

private:
	UPROPERTY(BlueprintReadOnly, EditAnywhere, meta = (AllowPrivateAccess = true))
	USceneComponent* SceneRoot;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, meta = (AllowPrivateAccess = true))
	UStaticMeshComponent* MeshComp;

	UPROPERTY(BlueprintReadWrite, Transient, meta = (AllowPrivateAccess = true))
	UTrackSplineComponent* FollowingTrack;

	UPROPERTY()
	AVehicleManager* VehicleManager;

	UPROPERTY()
	AVehicle* CachedVehicle;

	UPROPERTY(EditAnywhere)
	float MaxSpeed;

	UPROPERTY(EditAnywhere)
	float Acceleration;

	UPROPERTY(EditAnywhere)
	float Deceleration;
	float DecelerationMultiplier = 1;

	UPROPERTY(BlueprintReadWrite, Transient, meta = (AllowPrivateAccess = true))
	float Speed;

	UPROPERTY(BlueprintReadWrite, Transient, meta = (AllowPrivateAccess = true))
	float TravelledDistance;

	UPROPERTY(BlueprintReadOnly, Transient, meta = (AllowPrivateAccess = true))
	int NextPointIndex;
	UPROPERTY(BlueprintReadOnly, Transient, meta = (AllowPrivateAccess = true))
	float DistanceAtNextPoint;
	UPROPERTY(BlueprintReadOnly, Transient, meta = (AllowPrivateAccess = true))
	EForwardOrder ForwardOrder = EForwardOrder::Ascending;


	UPROPERTY(EditAnywhere)
	float TraceLength = 100;

	UPROPERTY(EditAnywhere)
	float TraceSpread = 30;

	UPROPERTY(EditAnywhere)
	float TraceAmount = 3;

	UPROPERTY(EditAnywhere)
	float HeightOffSet;

	UPROPERTY(EditAnywhere, meta = (AllowPrivateAccess = true))
	float TracePerSecond;
	float TraceDelay = 0.5f;
	float TraceTimer;

	bool bDecelerating = false;
	FCollisionQueryParams Params;
	bool IsActive = false;

};
