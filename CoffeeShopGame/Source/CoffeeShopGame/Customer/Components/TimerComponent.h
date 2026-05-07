// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "Systems/StatModificationSystem/Components/StatHandlerComponent.h"
#include "TimerComponent.generated.h"

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTimerFinishedSignature);
UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTimerStartedSignature);
UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTimerPausedSignature);
UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTimerResumedSignature);
UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTimerStoppedSignature);
UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTimerTickSignature, float, DeltaTime);
UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTimerAddedTimeSignature, float, TimeAdded);

UENUM(BlueprintType)
enum class ETimerAction : uint8
{
	Start UMETA(DisplayName = "Start"),
	Stop UMETA(DisplayName = "Stop"),
	Pause UMETA(DisplayName = "Pause")
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class COFFEESHOPGAME_API UTimerComponent : public UActorComponent
{
public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;

private:
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UTimerComponent();
	
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "Timer")
	void StartTimer(float Duration, FGameplayTag MeterStatTag);
	
	UFUNCTION(BlueprintCallable, Category = "Timer")
	void PauseTimer();

	UFUNCTION(BlueprintCallable, Category = "Timer")
	void ResumeTimer();
	
	UFUNCTION(BlueprintCallable, Category = "Timer")
	void StopTimer();
	
	UFUNCTION(BlueprintCallable, Category = "Timer")
	void AddTime(float time);
	
	UFUNCTION(BlueprintCallable, Category = "Timer")
	float GetRemainingTime() const;
	
	UFUNCTION(BlueprintCallable, Category = "Timer")
	float GetMaxTime() const;
	
	/// @return Time from start of the counter. 0 >= x <= End time 
	UFUNCTION(BlueprintCallable, Category = "Timer")
	float GetTimeElapsed() const;
	
	UFUNCTION(BlueprintCallable, Category = "Timer")
	bool IsTimerActive() const;
	
	UFUNCTION(BlueprintCallable, Category = "Timer")
	bool IsTimerPaused() const;
	
	//============================================ 
	//================ DELEGATES ================= 
	//============================================ 
	
	UPROPERTY(BlueprintAssignable)
	FOnTimerFinishedSignature OnTimerFinished;
	
	UPROPERTY(BlueprintAssignable)
	FOnTimerStartedSignature OnTimerStarted;
	
	UPROPERTY(BlueprintAssignable)
	FOnTimerPausedSignature OnTimerPaused;
	
	UPROPERTY(BlueprintAssignable)
	FOnTimerResumedSignature OnTimerResumed;
	
	UPROPERTY(BlueprintAssignable)
	FOnTimerTickSignature OnTimerTick;
	
	UPROPERTY(BlueprintAssignable)
	FOnTimerStoppedSignature OnTimerStopped;
	
	UPROPERTY(BlueprintAssignable)
	FOnTimerAddedTimeSignature OnTimerAddedTime;

private:
	UFUNCTION(Server, Reliable)
	void ServerStartTimer(float Duration, FGameplayTag MeterStatTag);

	UFUNCTION(Server, Reliable)
	void ServerPauseTimer();

	UFUNCTION(Server, Reliable)
	void ServerResumeTimer();

	UFUNCTION(Server, Reliable)
	void ServerStopTimer();

	UFUNCTION(Server, Reliable)
	void ServerAddTime(float Time);

	UFUNCTION()
	void TimeAppliedFromOutside(FGameplayTag Stat, float ValueApplied);

	UFUNCTION(Category = "Timer")
	void TimerFinished() const;

	UPROPERTY(Replicated)
	float TimerMaxTime = 0.f;

	//For start and stop
	UPROPERTY(Replicated)
	bool bTimerIsRunning = false;

	//For pause and resume
	UPROPERTY(Replicated)
	bool bTimerIsPaused = false;

	UPROPERTY(Replicated)
	FGameplayTag CurrentTimerTag;

	UPROPERTY()
	UStatHandlerComponent* StatHandler = nullptr;

};
