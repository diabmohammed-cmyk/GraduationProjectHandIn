// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Framework/Commands/Commands.h"
#include "CoffeeShopEditorStyle.h"

class FCoffeeShopEditorCommands : public TCommands<FCoffeeShopEditorCommands>
{
public:

	FCoffeeShopEditorCommands()
		: TCommands<FCoffeeShopEditorCommands>(TEXT("CoffeeShopEditor"), NSLOCTEXT("Contexts", "CoffeeShopEditor", "CoffeeShopEditor Plugin"), NAME_None, FCoffeeShopEditorStyle::GetStyleSetName())
	{
	}

	// TCommands<> interface
	virtual void RegisterCommands() override;

public:
	TSharedPtr<FUICommandInfo> OpenPluginWindow;
	TSharedPtr<FUICommandInfo> OpenItemEditor;
};