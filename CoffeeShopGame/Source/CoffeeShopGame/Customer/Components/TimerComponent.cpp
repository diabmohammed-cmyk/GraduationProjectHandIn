// TimerComponent.cpp
#include "TimerComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Systems/StatModificationSystem/GameTags.h"
#include "Systems/StatModificationSystem/Components/StatHandlerComponent.h"
#include "Net/UnrealNetwork.h"

void UTimerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    
    if (!GetOwner() || !GetOwner()->HasAuthority())
        return;
    
    if (!bTimerIsRunning || bTimerIsPaused)
        return;

    StatHandler->ApplyToMeterStatModified(CurrentTimerTag, DeltaTime*-1, true);

    float remainingTime = -1.0f;
    StatHandler->TryGetModifiedMeterStat(CurrentTimerTag, remainingTime);

    if (remainingTime <= 0.0f)
    {
        TimerFinished();

        StopTimer();
        return;
    }
    
    OnTimerTick.Broadcast(DeltaTime);
}

UTimerComponent::UTimerComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    SetIsReplicatedByDefault(true);
}

void UTimerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(UTimerComponent, TimerMaxTime);
    DOREPLIFETIME(UTimerComponent, bTimerIsRunning);
    DOREPLIFETIME(UTimerComponent, bTimerIsPaused);
    DOREPLIFETIME(UTimerComponent, CurrentTimerTag);
}

void UTimerComponent::BeginPlay()
{
    Super::BeginPlay();

    StatHandler = GetOwner()->FindComponentByClass<UStatHandlerComponent>();

    StatHandler->OnMeterStatApplied.AddDynamic(this, &UTimerComponent::TimeAppliedFromOutside);

    SetComponentTickEnabled(false);
}

void UTimerComponent::TimeAppliedFromOutside(FGameplayTag Stat, float ValueApplied)
{
    if (!GetOwner() || !GetOwner()->HasAuthority())
        return;

    if (!bTimerIsRunning || GetRemainingTime() <= 0.0f)
        return;

    if (Stat.MatchesTagExact(CurrentTimerTag))
        TimerMaxTime += ValueApplied;
}

void UTimerComponent::TimerFinished() const
{
    OnTimerFinished.Broadcast();
}

void UTimerComponent::StartTimer(float Duration, FGameplayTag MeterStatTag)
{
    if (!GetOwner() || !GetOwner()->HasAuthority())
    {
        ServerStartTimer(Duration, MeterStatTag);
        return;
    }
    
    if (bTimerIsRunning)
        return;

    if (!StatHandler)
        StatHandler = GetOwner()->FindComponentByClass<UStatHandlerComponent>();

    CurrentTimerTag = MeterStatTag;
    TimerMaxTime = Duration;
    
    StatHandler->SetMeterStatRaw(CurrentTimerTag, 0.0f);

    StatHandler->ApplyToMeterStatModified(CurrentTimerTag, TimerMaxTime, true);

    
    bTimerIsRunning = true;
    bTimerIsPaused = false;

    SetComponentTickEnabled(true);

    OnTimerStarted.Broadcast();
}

void UTimerComponent::PauseTimer()
{
    if (!GetOwner() || !GetOwner()->HasAuthority())
    {
        ServerPauseTimer();
        return;
    }

    if (!bTimerIsRunning)
    return;

    bTimerIsPaused = true;
    OnTimerPaused.Broadcast();

    SetComponentTickEnabled(false);
}

void UTimerComponent::ResumeTimer()
{
    if (!GetOwner() || !GetOwner()->HasAuthority())
    {
        ServerResumeTimer();
        return;
    }
    
    if (!bTimerIsRunning)
        return;

    if (!bTimerIsPaused)
        return;
    
    bTimerIsPaused = false;
    OnTimerResumed.Broadcast();

    SetComponentTickEnabled(true);
}

void UTimerComponent::StopTimer()
{
    if (!GetOwner() || !GetOwner()->HasAuthority())
    {
        ServerStopTimer();
        return;
    }

    if (!bTimerIsRunning)
        return;

    bTimerIsRunning = false;
    bTimerIsPaused = false;

    SetComponentTickEnabled(false);
    
    OnTimerStopped.Broadcast();
}

void UTimerComponent::AddTime(float time)
{
    if (!GetOwner() || !GetOwner()->HasAuthority())
    {
        ServerAddTime(time);
        return;
    }

    if (!bTimerIsRunning || time <= 0.0f)
        return;

    TimerMaxTime += time;
    float remainingTime = 0.0f;
    StatHandler->TryGetModifiedMeterStat(CurrentTimerTag, remainingTime);

    StatHandler->ApplyToMeterStatModified(CurrentTimerTag, time, true);
    
    OnTimerAddedTime.Broadcast(time);
}

float UTimerComponent::GetRemainingTime() const
{
    float remainingTime = 0.0f;
    StatHandler->TryGetModifiedMeterStat(CurrentTimerTag, remainingTime);

    return remainingTime;
}

float UTimerComponent::GetMaxTime() const
{    
    return TimerMaxTime;
}

float UTimerComponent::GetTimeElapsed() const
{
    float remainingTime = 0.0f;
    StatHandler->TryGetModifiedMeterStat(CurrentTimerTag, remainingTime);

    return TimerMaxTime - remainingTime;
}

bool UTimerComponent::IsTimerActive() const
{
    return bTimerIsRunning;
}

bool UTimerComponent::IsTimerPaused() const
{
    return bTimerIsPaused;
}

void UTimerComponent::ServerStartTimer_Implementation(float Duration, FGameplayTag MeterStatTag)
{
    StartTimer(Duration, MeterStatTag);
}

void UTimerComponent::ServerPauseTimer_Implementation()
{
    PauseTimer();
}

void UTimerComponent::ServerResumeTimer_Implementation()
{
    ResumeTimer();
}

void UTimerComponent::ServerStopTimer_Implementation()
{
    StopTimer();
}

void UTimerComponent::ServerAddTime_Implementation(float Time)
{
    AddTime(Time);
}
