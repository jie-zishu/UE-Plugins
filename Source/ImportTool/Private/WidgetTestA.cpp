#include "WidgetTestA.h"

#include "SlateOptMacros.h"

BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION

void SWidgetTestA::Construct(const FArguments& InArgs)
{
	FString InString = InArgs._InText.Get();
	// 此处*InString中的*不是表明任何指针含义，它的意思是只获取FString类型的InString变量中的字符串数据，忽略其他的数据。核心原因是因为%s只认识字符串
	GEngine->AddOnScreenDebugMessage(-1,5.f,FColor::Red,FString::Printf(TEXT("Atttribute is %s"),*InString));
	this -> ChildSlot
	[
		SNew(SVerticalBox)
		+SVerticalBox::Slot()
		[
			SNew(SButton).OnClicked(this,&SWidgetTestA::OnLoginButtonCLicked)
		]
		+SVerticalBox::Slot()
		[
			SNew(SHorizontalBox)
			+SHorizontalBox::Slot()
			[
				SNew(SButton)
			]
			+SHorizontalBox::Slot()
			[
				SNew(SButton)
			]
			+SHorizontalBox::Slot()
			[
				SNew(SButton)
			]
		]
	];
}
FReply SWidgetTestA::OnLoginButtonCLicked()
{
	GEngine->AddOnScreenDebugMessage
	(-1,5.f,FColor::Red,FString("Click The Button"));
	return FReply::Handled();
}

END_SLATE_FUNCTION_BUILD_OPTIMIZATION