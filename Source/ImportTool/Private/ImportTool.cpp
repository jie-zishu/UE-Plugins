// Copyright Epic Games, Inc. All Rights Reserved.

#include "ImportTool.h"
#include "ImportToolStyle.h"
#include "ImportToolCommands.h"
#include "LevelEditor.h"
#include "SBatchAnimImporter.h"
#include "Widgets/Docking/SDockTab.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Text/STextBlock.h"
#include "ToolMenus.h"
#include "WidgetTestA.h"

static const FName ImportToolTabName("ImportTool");

#define LOCTEXT_NAMESPACE "FImportToolModule"

void FImportToolModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	
	FImportToolStyle::Initialize();
	FImportToolStyle::ReloadTextures();

	FImportToolCommands::Register();
	
	PluginCommands = MakeShareable(new FUICommandList);

	// 绑定PluginCommands对应的“身份证”和“函数”
	PluginCommands->MapAction(
		FImportToolCommands::Get().OpenPluginWindow,
		FExecuteAction::CreateRaw(this, &FImportToolModule::PluginButtonClicked),
		FCanExecuteAction());

	UToolMenus::RegisterStartupCallback(FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FImportToolModule::RegisterMenus));
	
	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(ImportToolTabName, FOnSpawnTab::CreateRaw(this, &FImportToolModule::OnSpawnPluginTab))
		.SetDisplayName(LOCTEXT("FImportToolTabTitle", "ImportTool"))
		.SetMenuType(ETabSpawnerMenuType::Hidden);
}

void FImportToolModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.

	UToolMenus::UnRegisterStartupCallback(this);

	UToolMenus::UnregisterOwner(this);

	FImportToolStyle::Shutdown();

	FImportToolCommands::Unregister();

	FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(ImportToolTabName);
}
// 这一部分是设置UI的
TSharedRef<SDockTab> FImportToolModule::OnSpawnPluginTab(const FSpawnTabArgs& SpawnTabArgs)
{
	// 写明了UI中要返回的文字
	FText WidgetText = FText::Format(
		LOCTEXT("WindowWidgetText", "Add code to {0} in {1} to override this window's contents"),
		FText::FromString(TEXT("FImportToolModule::OnSpawnPluginTab")),
		FText::FromString(TEXT("ImportTool.cpp"))
		);

	// 返回的UI样式，其中用到了前面设置好的UI的文字
	return SNew(SDockTab)
		.TabRole(ETabRole::NomadTab)
		[
			//SNew(SWidgetTestA).InText(FString("Hello Slate"))
			SNew(SBatchAnimImporter)
			/*
			// Put your tab content here!
			SNew(SBox)
			.HAlign(HAlign_Center)
			.VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Text(WidgetText)
			]
			*/
		];
}

void FImportToolModule::PluginButtonClicked()
{
	FGlobalTabmanager::Get()->TryInvokeTab(ImportToolTabName);
}

void FImportToolModule::RegisterMenus()
{
	// Owner will be used for cleanup in call to UToolMenus::UnregisterOwner
	FToolMenuOwnerScoped OwnerScoped(this);

	{
		//创建菜单扩展
		UToolMenu* Menu = UToolMenus::Get()->ExtendMenu("LevelEditor.MainMenu.Window");
		{
			FToolMenuSection& Section = Menu->FindOrAddSection("WindowLayout");
			Section.AddMenuEntryWithCommandList(FImportToolCommands::Get().OpenPluginWindow, PluginCommands);
		}
	}

	{
		UToolMenu* ToolbarMenu = UToolMenus::Get()->ExtendMenu("LevelEditor.LevelEditorToolBar.PlayToolBar");
		{
			FToolMenuSection& Section = ToolbarMenu->FindOrAddSection("PluginTools");
			{
				// 这里是命令模式跟外观分离的设计，OpenPluginWindow是一个Info（身份证）中存的是“名字”“提示词”“图标”，它并不知道执行什么C++函数。
				FToolMenuEntry& Entry = Section.AddEntry(FToolMenuEntry::InitToolBarButton(FImportToolCommands::Get().OpenPluginWindow));
				// PluginCommands在前面的MakeAction记录了如果“OpenPluginWindow”所在的按钮被点击，则触发MakeAction中记录的函数。
				Entry.SetCommandList(PluginCommands);
			}
		}
	}
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FImportToolModule, ImportTool)