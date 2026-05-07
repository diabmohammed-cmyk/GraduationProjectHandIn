// Copyright Epic Games, Inc. All Rights Reserved.

#include "CoffeeShopEditor.h"
#include "CoffeeShopEditorStyle.h"
#include "CoffeeShopEditorCommands.h"
#include "LevelEditor.h"
#include "Widgets/Docking/SDockTab.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Text/STextBlock.h"
#include "ToolMenus.h"
#include "EditorUtilityWidgetBlueprint.h"
#include "EditorUtilitySubsystem.h"

static const FName CoffeeShopEditorTabName("CoffeeShopEditor");

#define LOCTEXT_NAMESPACE "FCoffeeShopEditorModule"

void FCoffeeShopEditorModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	
	FCoffeeShopEditorStyle::Initialize();
	FCoffeeShopEditorStyle::ReloadTextures();

	FCoffeeShopEditorCommands::Register();
	
	PluginCommands = MakeShareable(new FUICommandList);

	PluginCommands->MapAction(
		FCoffeeShopEditorCommands::Get().OpenPluginWindow,
		FExecuteAction::CreateRaw(this, &FCoffeeShopEditorModule::PluginButtonClicked),
		FCanExecuteAction());

	PluginCommands->MapAction(
		FCoffeeShopEditorCommands::Get().OpenItemEditor,
		FExecuteAction::CreateRaw(this, &FCoffeeShopEditorModule::ItemEditorButtonClicked),
		FCanExecuteAction());

	UToolMenus::RegisterStartupCallback(FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FCoffeeShopEditorModule::RegisterMenus));
	
	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(CoffeeShopEditorTabName, FOnSpawnTab::CreateRaw(this, &FCoffeeShopEditorModule::OnSpawnPluginTab))
		.SetDisplayName(LOCTEXT("FCoffeeShopEditorTabTitle", "CoffeeShopEditor"))
		.SetMenuType(ETabSpawnerMenuType::Hidden);
}

void FCoffeeShopEditorModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.

	UToolMenus::UnRegisterStartupCallback(this);

	UToolMenus::UnregisterOwner(this);

	FCoffeeShopEditorStyle::Shutdown();

	FCoffeeShopEditorCommands::Unregister();

	FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(CoffeeShopEditorTabName);
}

TSharedRef<SDockTab> FCoffeeShopEditorModule::OnSpawnPluginTab(const FSpawnTabArgs& SpawnTabArgs)
{
	FText WidgetText = FText::Format(
		LOCTEXT("WindowWidgetText", "Add code to {0} in {1} to override this window's contents"),
		FText::FromString(TEXT("FCoffeeShopEditorModule::OnSpawnPluginTab")),
		FText::FromString(TEXT("CoffeeShopEditor.cpp"))
		);

	return SNew(SDockTab)
		.TabRole(ETabRole::NomadTab)
		[
			// Put your tab content here!
			SNew(SBox)
			.HAlign(HAlign_Center)
			.VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Text(WidgetText)
			]
		];
}

void FCoffeeShopEditorModule::PluginButtonClicked()
{
	FGlobalTabmanager::Get()->TryInvokeTab(CoffeeShopEditorTabName);
}

void FCoffeeShopEditorModule::ItemEditorButtonClicked()
{
	UObject* WidgetObj = LoadObject<UObject>(nullptr, TEXT("/CoffeeShopEditor/ItemEditor/EUW_ItemEditor"));
	UEditorUtilityWidgetBlueprint* WidgetBP = Cast<UEditorUtilityWidgetBlueprint>(WidgetObj);

	if (WidgetBP)
	{
		UEditorUtilitySubsystem* EditorUtilitySubsystem = GEditor->GetEditorSubsystem<UEditorUtilitySubsystem>();
		EditorUtilitySubsystem->SpawnAndRegisterTab(WidgetBP);
	}
}

void FCoffeeShopEditorModule::RegisterMenus()
{
	// Owner will be used for cleanup in call to UToolMenus::UnregisterOwner
	FToolMenuOwnerScoped OwnerScoped(this);

	{
		UToolMenu* Menu = UToolMenus::Get()->ExtendMenu("LevelEditor.MainMenu.Window");
		{
			FToolMenuSection& Section = Menu->FindOrAddSection("WindowLayout");
			Section.AddMenuEntryWithCommandList(FCoffeeShopEditorCommands::Get().OpenPluginWindow, PluginCommands);
		}
	}

	{
		UToolMenu* ToolbarMenu = UToolMenus::Get()->ExtendMenu("LevelEditor.LevelEditorToolBar.PlayToolBar");
		{
			FToolMenuSection& Section = ToolbarMenu->FindOrAddSection("PluginTools");
			{
				FToolMenuEntry& Entry = Section.AddEntry(FToolMenuEntry::InitToolBarButton(FCoffeeShopEditorCommands::Get().OpenPluginWindow));
				Entry.SetCommandList(PluginCommands);
			}
		}
	}

	{
		UToolMenu* ToolbarMenu = UToolMenus::Get()->ExtendMenu("LevelEditor.LevelEditorToolBar.AssetsToolBar");
		{
			FToolMenuSection& Section = ToolbarMenu->FindOrAddSection("Content");
			{
				FToolMenuEntry& Entry = Section.AddEntry(FToolMenuEntry::InitToolBarButton(FCoffeeShopEditorCommands::Get().OpenItemEditor));
				Entry.SetCommandList(PluginCommands);
				Entry.Icon = FSlateIcon(FAppStyle::GetAppStyleSetName(), "Sequencer.AllowSequencerEditsOnly");
			}
		}
	}
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FCoffeeShopEditorModule, CoffeeShopEditor)