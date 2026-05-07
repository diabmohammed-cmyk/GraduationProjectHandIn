// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/VehicleSystem/Actor/Vehicle.h"
#include "Systems/VehicleSystem/VehicleManager.h"

// Have 1 issues, how can I resolve 2 cars running into each other

// Sets default values
AVehicle::AVehicle()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(SceneRoot);
}

// Called when the game starts or when spawned
void AVehicle::BeginPlay()
{
	Super::BeginPlay();
	
	TraceDelay = 1.f / TracePerSecond;
	Params.AddIgnoredActor(this);

}

// Called every frame
void AVehicle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	Update(DeltaTime);
}

void AVehicle::Activate(UTrackSplineComponent* InFollowingTrack)
{
	if (!InFollowingTrack)
		return;

	FollowingTrack = InFollowingTrack;

	MeshComp->SetVisibility(true);
	ForwardOrder = FollowingTrack->GetForwardOrder();
	DistanceAtNextPoint = 0;

	if (ForwardOrder == EForwardOrder::Ascending)
	{
		NextPointIndex = 0;
		TravelledDistance = 0;
	}
	else
	{
		NextPointIndex = FollowingTrack->GetNumberOfSplinePoints() - 1;
		TravelledDistance = 0;
	}
}

void AVehicle::Deactivate()
{
	MeshComp->SetVisibility(false);
	TravelledDistance = 0;
	FollowingTrack = nullptr;
	SetActorLocation(FVector(0, 0, -1000));
}

#include "DrawDebugHelpers.h"
void AVehicle::Update(float DeltaTime)
{
	if (!FollowingTrack)
		return;

	if(TraceTimer >= TraceDelay)
	{
		bDecelerating = false;
		FHitResult Hit;
		FVector Start = GetActorLocation() + FVector(0, 0, HeightOffSet);
		float StartRotation = -((TraceAmount - 1) / 2 * TraceSpread);
		float Length = TraceLength + (Speed * Speed) / (2 * Deceleration);

		for (int i = 0; i < TraceAmount; i++)
		{
			FVector End = Start + GetActorForwardVector().RotateAngleAxis(StartRotation + (TraceSpread * i), FVector::UpVector) * Length;
			bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_GameTraceChannel3, Params);
			//DrawDebugLine(GetWorld(), Start, End, bHit ? FColor::Red : FColor::Green, false, 0.1f);

			if (bHit)
			{
				// Currently trace can only hit 2 types of object, vehicle and the invisible blocker in traffic light
				if (AVehicle* OtherVehicle = Cast<AVehicle>(Hit.GetActor()))
				{
					// If we're following another vehicle, slow down so I don't crash into the other vehicle
					if (CachedVehicle == OtherVehicle)
					{
						bDecelerating = true;
						DecelerationMultiplier = Length / FVector::Distance(GetActorLocation(), Hit.ImpactPoint);
						break;
					}
					else
					{
						if (IsTurning() && OtherVehicle->IsTurning())
						{
							if (DistanceToNextPoint() > OtherVehicle->DistanceToNextPoint())
							{
								bDecelerating = true;
								DecelerationMultiplier = Length / FVector::Distance(GetActorLocation(), Hit.ImpactPoint);
								CachedVehicle = OtherVehicle;
								break;
							}
						}

						// If I'm truning, make way for the other vehicle
						if(IsTurning() || OtherVehicle->FollowingTrack == FollowingTrack)
						{
							bDecelerating = true;
							DecelerationMultiplier = Length / FVector::Distance(GetActorLocation(), Hit.ImpactPoint);
							CachedVehicle = OtherVehicle;
							break;
						}

						// Need to add some logic to resolve both vehicle turning
						// Gonna stop here for now, otherwise I can't finish my task for this week
					}
				}
				else // If the trace did hit another vehicle, we can assume it hit the traffic light blocker, which we just want the vehicle to slow down
				{
					bDecelerating = true;
					DecelerationMultiplier = Length / FVector::Distance(GetActorLocation(), Hit.ImpactPoint);
					break;
				}
			}
		}

		TraceTimer = 0;
	}
	else
	{
		TraceTimer += DeltaTime;
	}

	if (bDecelerating)
	{
		Speed -= Deceleration * DecelerationMultiplier * DeltaTime;
		if (Speed < 0)
			Speed = 0;
	}
	else
	{
		Speed += Acceleration * DeltaTime;
		if (Speed > MaxSpeed)
			Speed = MaxSpeed;
	}

	TravelledDistance += Speed * DeltaTime;

	if(DistanceAtNextPoint <= TravelledDistance)
	{
		if (FollowingTrack->HaveConnectionAtPoint(NextPointIndex))
		{
			TArray<FTrackConnectionData>& Connections = FollowingTrack->GetConnectionDataAtPoint(NextPointIndex)->Connections;

			int RandMax = Connections.Num() - 1;
			RandMax += HasFinished() ? 0 : 1;
			int RandIndex = FMath::RandRange(0, RandMax);

			if (RandIndex < Connections.Num())
			{
				FTrackConnectionData& Data = Connections[RandIndex];

				if (!Data.OtherSpline->HaveReachedEnd(Data.EndPointIndex))
				{
					FollowingTrack = Data.OtherSpline;
					ForwardOrder = FollowingTrack->GetForwardOrder();
					NextPointIndex = Data.EndPointIndex;
					float Surplus = TravelledDistance - DistanceAtNextPoint;
					if (ForwardOrder == EForwardOrder::Ascending)
						TravelledDistance = FollowingTrack->GetDistanceAlongSplineAtSplinePoint(NextPointIndex) + Surplus;
					else
						TravelledDistance = FollowingTrack->GetSplineLength() - FollowingTrack->GetDistanceAlongSplineAtSplinePoint(NextPointIndex) + Surplus;
				}
			}
		}
		else if(HasFinished())
		{
			VehicleManager->DeactivateCar(this);  
			return;
		}

		NextPointIndex += (ForwardOrder == EForwardOrder::Ascending ? 1 : -1);

		if (ForwardOrder == EForwardOrder::Ascending)
			DistanceAtNextPoint = FollowingTrack->GetDistanceAlongSplineAtSplinePoint(NextPointIndex);
		else
			DistanceAtNextPoint = FollowingTrack->GetSplineLength() - FollowingTrack->GetDistanceAlongSplineAtSplinePoint(NextPointIndex);
	}

	float DistanceOnSpline = (ForwardOrder == EForwardOrder::Ascending ? TravelledDistance : FollowingTrack->GetSplineLength() - TravelledDistance);
	FRotator Rotation = FollowingTrack->GetRotationAtDistanceAlongSpline(DistanceOnSpline, ESplineCoordinateSpace::World);
	if (ForwardOrder == EForwardOrder::Descending)
		Rotation = FRotator(-Rotation.Pitch, Rotation.Yaw - 180, Rotation.Roll);

	SetActorLocationAndRotation(FollowingTrack->GetLocationAtDistanceAlongSpline(DistanceOnSpline, ESplineCoordinateSpace::World), Rotation);
}

bool AVehicle::HasFinished()
{
	if (!FollowingTrack)
		return true;

	if (FollowingTrack->GetForwardOrder() == EForwardOrder::Ascending)
		return NextPointIndex >= FollowingTrack->GetNumberOfSplinePoints() - 1;
	else
		return NextPointIndex <= 0;
}

bool AVehicle::IsTurning()
{
	if(!FollowingTrack)
		return true;

	// By design of the system, main splines are meant to be the main road while subsplines are available path to deviate from the main road
	// So not on a main spline should mean you're on a sub-road turning to another main road
	return !FollowingTrack->IsMainSpline();
}

float AVehicle::DistanceToNextPoint()
{
	if (!FollowingTrack)
		return 100000;

	return (ForwardOrder == EForwardOrder::Ascending) ?
		FollowingTrack->GetDistanceAlongSplineAtSplinePoint(NextPointIndex) - TravelledDistance :
		FollowingTrack->GetSplineLength() - FollowingTrack->GetDistanceAlongSplineAtSplinePoint(NextPointIndex) - TravelledDistance;
}

void AVehicle::Setup(AVehicleManager* InManager, FVehicleSpawnData VehicleSpawnData)
{
	VehicleManager = InManager;
	MeshComp->SetStaticMesh(VehicleSpawnData.Mesh);
	MaxSpeed = FMath::RandRange(VehicleSpawnData.MaxVelocityRange.Min, VehicleSpawnData.MaxVelocityRange.Max);
	Acceleration = FMath::RandRange(VehicleSpawnData.MaxAccelerationRange.Min, VehicleSpawnData.MaxAccelerationRange.Max);
	Deceleration = FMath::RandRange(VehicleSpawnData.MaxDecelerationRange.Min, VehicleSpawnData.MaxDecelerationRange.Max);
}
