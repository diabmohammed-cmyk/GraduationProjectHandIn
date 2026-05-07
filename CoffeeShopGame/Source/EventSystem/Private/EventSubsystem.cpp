 //Fill out your copyright notice in the Description page of Project Settings.


#include "EventSubsystem.h"
#include "TimeSubsystem.h"
#include "EventAnnouncer.h"

void UEventSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	UWorld* World = GetWorld();

#if WITH_EDITOR
	if (!World->IsGameWorld())
		return;
#endif

	FSoftClassPath AnnouncerPath(TEXT("/Game/EventSystem/BP_EventAnnouncer.BP_EventAnnouncer_C"));
	UClass* AnnoucerClass = AnnouncerPath.TryLoadClass<AActor>();
	checkf(AnnoucerClass != nullptr, TEXT("expected non-null class"));
	Announcer = World->SpawnActor<AEventAnnouncer>(AnnoucerClass);

	const UEventSystemSetting* Setting = UEventSystemSetting::GetEventSettings();

	if (Setting)
	{
		UEventCollection* EventCollection = Setting->EventCollection.LoadSynchronous();

		if (EventCollection)
		{
			for (int i = 0; i < EventCollection->Events.Num(); i++)
			{
				if (EventCollection->Events[i].RepeatingDays != 0)
					RepeatingEvents.Add(EventCollection->Events[i]);
				else
					OneTimeEvents.FindOrAdd(EvaluateTotalDays(EventCollection->Events[i].TriggerTime.Date)).List.Add(EventCollection->Events[i]);
			}
		}
	}
}

void UEventSubsystem::PostInitialize()
{
	Super::PostInitialize();

	if (UWorld* World = GetWorld())
		TimeSubsystem = World->GetSubsystem<UTimeSubsystem>();
}

void UEventSubsystem::Tick(float DeltaTime)
{
	if (!TimeSubsystem->IsInitialized || GetWorld()->GetNetMode() == NM_Client)
		return;
	
	FTimeDate CurrentTimeDate = TimeSubsystem->GetTimeDate();

	for(auto& Event : RepeatingEvents)
	{
		if (CurrentTimeDate.Time >= Event.TriggerTime.Time && Event.RepeatingDays & (1 << ((int)CurrentTimeDate.Date.WeekDay - 1)) && Event.TriggeredDay != CurrentTimeDate.Date)
		{
			OnEventTriggeredDelegate.Broadcast(Event.Event, Event.DataContainer);
			Announcer->InvokeEvent(Event.Event.GetTagName(), Event.DataContainer);
			Event.TriggeredDay = CurrentTimeDate.Date;
		}
	}

	FEventList* EventsOnDay = OneTimeEvents.Find(EvaluateTotalDays(CurrentTimeDate.Date));

	if (!EventsOnDay)
		return;

	for(auto& Event : EventsOnDay->List)
	{
		if (CurrentTimeDate.Time >= Event.TriggerTime.Time && Event.TriggerTime.Date.Year == CurrentTimeDate.Date.Year && Event.TriggeredDay != CurrentTimeDate.Date)
		{
			OnEventTriggeredDelegate.Broadcast(Event.Event, Event.DataContainer);
			Announcer->InvokeEvent(Event.Event.GetTagName(), Event.DataContainer);
			Event.TriggeredDay = CurrentTimeDate.Date;
		}
	}
}

TStatId UEventSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UEventSubsystem, STATGROUP_Tickables);
}

void UEventSubsystem::Deinitialize()
{
	Super::Deinitialize();

	if (Announcer)
	{
		Announcer->Destroy();
		Announcer = nullptr;
	}
}

AEventAnnouncer* UEventSubsystem::GetEventAnnouncer()
{
	if (Announcer)
		return Announcer;

	return nullptr;
}

int32 UEventSubsystem::EvaluateTotalDays(FDate& Date)
{
	bool bIsLeapYear = (Date.Year % 4 == 0) && (!(Date.Year % 100 == 0) || (Date.Year % 400 == 0));

	int32 TotalDays = (Date.Month - 1) * 30 + Date.Day;

	// Adjust for leap year if current month is after February
	TotalDays -= (Date.Month > 2) ? (bIsLeapYear ? 1 : 2) : 0;

	// Add days for months that have 31 days
	TotalDays += (Date.Month <= 7) ? ((Date.Month) / 2) : (Date.Month + 1 / 2);

	return TotalDays;
}
