// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Framework/Commands/Commands.h"
#include "ImportToolStyle.h"

class FImportToolCommands : public TCommands<FImportToolCommands>
{
public:

	FImportToolCommands()
		: TCommands<FImportToolCommands>(TEXT("ImportTool"), NSLOCTEXT("Contexts", "ImportTool", "ImportTool Plugin"), NAME_None, FImportToolStyle::GetStyleSetName())
	{
	}

	// TCommands<> interface
	virtual void RegisterCommands() override;

public:
	TSharedPtr< FUICommandInfo > OpenPluginWindow;
};