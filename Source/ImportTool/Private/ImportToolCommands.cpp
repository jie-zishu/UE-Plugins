// Copyright Epic Games, Inc. All Rights Reserved.

#include "ImportToolCommands.h"

#define LOCTEXT_NAMESPACE "FImportToolModule"

void FImportToolCommands::RegisterCommands()
{
	UI_COMMAND(OpenPluginWindow, "ImportTool", "Bring up ImportTool window", EUserInterfaceActionType::Button, FInputChord());
}

#undef LOCTEXT_NAMESPACE
