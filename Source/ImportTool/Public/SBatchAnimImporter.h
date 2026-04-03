#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class SBatchAnimImporter : public SCompoundWidget
{
	public:
	SLATE_BEGIN_ARGS(SBatchAnimImporter){}
		
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
	private:
		// 绑定的按钮点击事件
		FReply OnBrowserFilesClicked();
		FReply OnBrowserDestPathClicked();
		FReply OnImportClicked();
	
		// 用于存储选中的所有文件的的绝对路径
		TArray<FString> SelectedFilesPaths;

		// UI控件指针
		TSharedPtr<class SEditableTextBox> FilePathDisplayBox;
		TSharedPtr<class SEditableTextBox> DeleteStringBox;
		TSharedPtr<class SEditableTextBox> ReplaceStringBox;
		TSharedPtr<class SEditableTextBox> DestPathBox;

		// 用来保存用户在 UI 上选择的骨骼的引擎路径
		FString SelectedSkeletonPath;
		// 当用户在 UI 上选定/更改骨骼时触发的事件
		void OnSkeletonSelected(const struct FAssetData& AssetData);
		// 让 UI 知道当前选中的是哪个骨骼（用于在框里显示名字）
		FString GetSelectedSkeletonPath() const;
};