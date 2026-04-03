#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class IMPORTTOOL_API SWidgetTestA : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SWidgetTestA){}
		SLATE_ATTRIBUTE(FString,InText);
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
private:
	FReply OnLoginButtonCLicked();
};
