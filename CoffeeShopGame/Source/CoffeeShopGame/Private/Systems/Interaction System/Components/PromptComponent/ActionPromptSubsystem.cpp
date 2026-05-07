#include "Systems/Interaction System/Components/PromptComponent/ActionPromptSubsystem.h"
#include "Blueprint/UserWidget.h"
#include "Systems/Interaction System/Components/PromptComponent/ActionPromptsData.h"
#include "Systems/Interaction System/Components/PromptComponent/PlayerPromptWidget.h"
#include "Systems/Interaction System/Components/PromptComponent/PromptWidgetBox.h"

void UActionPromptSubsystem::InitSubsystem(UActionPromptsData* InActionPromptsData, TSubclassOf<UPromptWidgetBox> InPromptWidgetBox,
                                           TSubclassOf<UPlayerPromptWidget> InPlayerPromptWidgetClass)
{
	ActionPromptsData = InActionPromptsData;
	PromptWidgetBoxClass = InPromptWidgetBox;
	PlayerPromptWidgetClass = InPlayerPromptWidgetClass;
}

UActionPromptsData* UActionPromptSubsystem::GetActionPromptsData()
{
	return ActionPromptsData;
}

FPrompt UActionPromptSubsystem::GetPrompt(EAction Action)
{
	for (auto ActionPromptDataEntry : ActionPromptsData->GetEntries())
	{
		if (ActionPromptDataEntry.Action == Action) return ActionPromptDataEntry.Prompt;
	}
	return FPrompt();
}

UPromptWidgetBox* UActionPromptSubsystem::CreatePromptWidgetBox()
{
	if (!PromptWidgetBoxClass) return nullptr;
	return CreateWidget<UPromptWidgetBox>(GetWorld(), PromptWidgetBoxClass);
}

UPlayerPromptWidget* UActionPromptSubsystem::CreatePlayerPromptWidget(APlayerController* OwningPlayerController)
{
	if (!PlayerPromptWidgetClass) return nullptr;
	return CreateWidget<UPlayerPromptWidget>(OwningPlayerController, PlayerPromptWidgetClass);
}
