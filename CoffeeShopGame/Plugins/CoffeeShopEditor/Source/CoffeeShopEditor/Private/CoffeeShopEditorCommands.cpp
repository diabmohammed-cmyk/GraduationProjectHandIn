// Copyright Epic Games, Inc. All Rights Reserved.

#include "CoffeeShopEditorCommands.h"

#define LOCTEXT_NAMESPACE "FCoffeeShopEditorModule"

void FCoffeeShopEditorCommands::RegisterCommands()
{
	UI_COMMAND(OpenPluginWindow, "CoffeeShopEditor", "Bring up CoffeeShopEditor window", EUserInterfaceActionType::Button, FInputChord());
	UI_COMMAND(OpenItemEditor, "CoffeeShopEditor", "Being up Item Editor Window", EUserInterfaceActionType::Button, FInputChord());
}

#undef LOCTEXT_NAMESPACE
