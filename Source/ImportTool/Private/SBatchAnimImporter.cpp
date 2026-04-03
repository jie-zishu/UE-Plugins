#include "SBatchAnimImporter.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Layout/SScrollBox.h"

// --- 核心功能所需的引擎头文件 ---
#include "DesktopPlatformModule.h"     // 系统文件选择器
#include "IDesktopPlatform.h"
#include "AssetToolsModule.h"          // 资产导入工具
#include "IAssetTools.h"
#include "Factories/FbxImportUI.h"     // FBX 导入设置
#include "AssetImportTask.h"           // 导入任务对象
#include "MaterialPropertyHelpers.h"
#include "Misc/MessageDialog.h"        // 弹窗提示
#include "Framework/Application/SlateApplication.h"
#include "HAL/PlatformFileManager.h" 
#include "Misc/Paths.h"
#include "PropertyCustomizationHelpers.h" // 包含 SObjectPropertyEntryBox

BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION

void SBatchAnimImporter::Construct(const FArguments& InArgs)
{
	ChildSlot
	[
		SNew(SScrollBox) // 用 ScrollBox 防止界面太小被切掉
		+ SScrollBox::Slot().Padding(10.f)
		[
			SNew(SVerticalBox)

			// 文件选择
			+ SVerticalBox::Slot().AutoHeight().Padding(0,0,0,10)
			[
				SNew(SHorizontalBox)
				+SHorizontalBox::Slot().VAlign(VAlign_Center).AutoWidth().Padding(0,0,10,0)
				[
					SNew(STextBlock).Text(FText::FromString(TEXT("选择动画文件：")))
				]
				+ SHorizontalBox::Slot().FillWidth(1.0f).Padding(0,0,10,0)
				[
					SAssignNew(FilePathDisplayBox,SEditableTextBox)
					.IsReadOnly(true)
					.HintText(FText::FromString(TEXT("请点击右侧按钮选择文件...")))
				]
				+ SHorizontalBox::Slot().AutoWidth()
				[
					SNew(SButton)
					.Text(FText::FromString(TEXT("浏览...")))
					.OnClicked(this, &SBatchAnimImporter::OnBrowserFilesClicked)
				]
			]
			// 重命名规则
			+ SVerticalBox::Slot().AutoHeight().Padding(0,0,0,10)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().VAlign(VAlign_Center).AutoWidth().Padding(0,0,10,0)
				[
					SNew(STextBlock).Text(FText::FromString(TEXT("删除字符串：")))
				]
				+ SHorizontalBox::Slot().FillWidth(0.5f).Padding(0,0,20,0)
				[
					SAssignNew(DeleteStringBox, SEditableTextBox)
				]
				+ SHorizontalBox::Slot().VAlign(VAlign_Center).AutoWidth().Padding(0,0,10,0)
				[
					SNew(STextBlock).Text(FText::FromString(TEXT("替换为：")))
				]
				+ SHorizontalBox::Slot().FillWidth(0.5f).Padding(0,0,20,0)
				[
					SAssignNew(ReplaceStringBox,SEditableTextBox)
				]
			]
			// 选择目标骨骼
			+ SVerticalBox::Slot().AutoHeight().Padding(0,0,0,10)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().VAlign(VAlign_Center).AutoWidth().Padding(0,0,10,0)
				[
					SNew(STextBlock).Text(FText::FromString(TEXT("目标骨骼（必选）:")))
				]
				+ SHorizontalBox::Slot().FillWidth(1.0f).Padding(0,0,10,0)
				[
					SNew(SObjectPropertyEntryBox)
					.AllowedClass(USkeleton::StaticClass()) // 限制只能选 USkeleton（骨骼）
					.OnObjectChanged(this,&SBatchAnimImporter::OnSkeletonSelected) // 绑定选择事件
					.ObjectPath(this,&SBatchAnimImporter::GetSelectedSkeletonPath) // 绑定显示逻辑
					.DisplayThumbnail(true) // 显示骨骼缩略图
				]
			]
			// 导入路径与确认按钮
			+ SVerticalBox::Slot().AutoHeight().Padding(0,0,0,20)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().VAlign(VAlign_Center).AutoWidth().Padding(0,0,10,0)
				[
					SNew(STextBlock).Text(FText::FromString(TEXT("项目内文件路径:")))
				]
				+SHorizontalBox::Slot().FillWidth(1.0f).Padding(0,0,10,0)
				[
					SAssignNew(DestPathBox, SEditableTextBox)
					.Text(FText::FromString(TEXT("/Game/Animations"))) // 默认提供
					.HintText(FText::FromString(TEXT("请点击右侧按钮选择导入路径...")))
				]
				+ SHorizontalBox::Slot().AutoWidth()
				[
					SNew(SButton)
					.Text(FText::FromString(TEXT("浏览...")))
					.OnClicked(this, &SBatchAnimImporter::OnBrowserDestPathClicked)
				]
			]
			// 独立居中的导入按钮
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
			[
				SNew(SButton)
				.Text(FText::FromString(TEXT("执行批量导入")))
				.OnClicked(this, &SBatchAnimImporter::OnImportClicked)
			]
		]

			
	];
}

END_SLATE_FUNCTION_BUILD_OPTIMIZATION
// 点击浏览按钮获取导入文件的逻辑
FReply SBatchAnimImporter::OnBrowserFilesClicked()
{
	IDesktopPlatform* DesktopPlatform = FDesktopPlatformModule::Get();
	if (DesktopPlatform)
	{
		// 获取当前编辑器主窗口句柄，防止文件选择框被压在后面
		const void* ParentWindowHandle = FSlateApplication::Get().FindBestParentWindowHandleForDialogs(nullptr);
		const FString Title = TEXT("选择需要导入的动画FBX文件");
		const FString DefaultPath = FPaths::ProjectDir(); // 默认打开项目目录
		const FString FilesType = TEXT("FBX Files (*.fbx)|*.fbx");

		// 清空上次的选择
		SelectedFilesPaths.Empty();

		// 呼叫系统自带的文件多选择框
		bool bOpened = DesktopPlatform->OpenFileDialog(
			ParentWindowHandle,
			Title,
			DefaultPath,
			TEXT(""),
			FilesType,
			EFileDialogFlags::Multiple,// 允许选择多个文件
			SelectedFilesPaths
		);

		if (bOpened && SelectedFilesPaths.Num() > 0)
		{
			FString DisplayText = FString::Printf(TEXT("已选择 %d 个文件"),SelectedFilesPaths.Num());
			FilePathDisplayBox->SetText(FText::FromString(DisplayText));
		}
	}
	return FReply::Handled();
}
// 点击浏览按钮获取导入文件要存储的路径
FReply SBatchAnimImporter::OnBrowserDestPathClicked()
{
	IDesktopPlatform* DesktopPlatform = FDesktopPlatformModule::Get();
	if (DesktopPlatform)
	{
		// 获取当前编辑器主窗口句柄，防止文件选择框被压在后面
		const void* ParentWindowHandle = FSlateApplication::Get().FindBestParentWindowHandleForDialogs(nullptr);
		FString OutFolderName;

		// 获取当前项目 Content 文件夹在电脑上的绝对路径
		FString ContentDir = FPaths::ConvertRelativePathToFull(FPaths::ProjectContentDir());

		// 呼叫系统自带的”选择文件夹“对话框
		bool bOpened = DesktopPlatform->OpenDirectoryDialog(
			ParentWindowHandle,
			TEXT("请选择当前项目 Content 目录下的文件夹"),
			ContentDir,
			OutFolderName
		);
		if (bOpened && !OutFolderName.IsEmpty())
		{
			// 统一路径格式（把所有的反斜杠\换成正斜杠/，防止比对出错）
			FPaths::MakeStandardFilename(OutFolderName);
			FPaths::MakeStandardFilename(ContentDir);

			// 校验 1：确保用户选择的文件夹必须在当前项目的 Content 目录之内
			if (OutFolderName.StartsWith(ContentDir))
			{
				// RightChop，在左边剔除指定长度的字符
				FString RelativePath = OutFolderName.RightChop(ContentDir.Len());
				FString EnginePath = TEXT("/Game");

				if (!RelativePath.IsEmpty())
				{
					if (!RelativePath.StartsWith(TEXT("/")))
					{
						EnginePath += TEXT("/");
					}
					EnginePath += RelativePath;
				}
				DestPathBox->SetText(FText::FromString(EnginePath));
			}
			else
			{
				FMessageDialog::Open(EAppMsgType::Ok,FText::FromString(TEXT("错误：必须选择当前项目 Content 目录下的文件夹！")));
			}
		}
	}
	return FReply::Handled();
}
// 导入按钮
FReply SBatchAnimImporter::OnImportClicked()
{
	if (SelectedFilesPaths.Num() == 0)
	{
		FMessageDialog::Open(EAppMsgType::Ok,FText::FromString(TEXT("请先选择要导入的文件!")));
		return  FReply::Handled();
	}
	

	// 1. 获取输入框里的文本内容
	FString StrToDelete = DeleteStringBox->GetText().ToString();
	FString StrToReplace = ReplaceStringBox->GetText().ToString();
	FString DestPath = DestPathBox->GetText().ToString();

	// 校验 1：必须以 /Game 开头
	if (!DestPath.StartsWith(TEXT("/Game")))
	{
		FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(TEXT("目标路径格式错误！必须以 /Game 开头。")));
		return FReply::Handled();
	}

	// 校验 2：真实性校验。把 /Game/xxx 还原成电脑绝对路径，去系统里查水表
	FString RelativePath = DestPath.RightChop(5); // 砍掉 "/Game" 这5个字符
	FString AbsolutePathToCheck = FPaths::ConvertRelativePathToFull(FPaths::ProjectContentDir()) + RelativePath;
	FPaths::MakeStandardFilename(AbsolutePathToCheck);

	// 使用平台文件管理器去硬盘上检查这个文件夹到底存不存在
	IPlatformFile& PlatformFile = FPlatformFileManager::Get().GetPlatformFile();
	if (!PlatformFile.DirectoryExists(*AbsolutePathToCheck))
	{
		FString ErrorMsg = FString::Printf(TEXT("错误：找不到指定的目标路径！\n输入的路径: %s\n物理路径: %s\n请确保该文件夹在引擎内容浏览器中已经存在。"), *DestPath, *AbsolutePathToCheck);
		FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(ErrorMsg));
		return FReply::Handled(); // 阻断流程，退出函数
	}

	// 2. 核心设置：自动创建 FBX 导入配置对象 (这取代了人工点击弹窗)
	UFbxImportUI* ImportUI = NewObject<UFbxImportUI>();
	ImportUI->bImportAnimations = true;				// 开启导入动画
	ImportUI->bImportMesh = false;					// 【核心要求】不需要骨骼网格体
	ImportUI->bImportMaterials = false;				// 不需要材质
	ImportUI->bImportTextures = false;				// 不需要贴图
	ImportUI->MeshTypeToImport = FBXIT_Animation;	// 告诉系统这是纯动画数据

	// 3. 骨骼选择，【核心校验】如果用户没选骨骼，直接拦截报错
	if (SelectedSkeletonPath.IsEmpty())
	{
		FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(TEXT("必须选择一个目标骨骼才能导入动画！")));
		return FReply::Handled();
	}
	// 加载用户在UI上选定的骨骼
	USkeleton* TargetSkeleton = LoadObject<USkeleton>(nullptr, *SelectedSkeletonPath);
	if (!TargetSkeleton)
	{
		FMessageDialog::Open(EAppMsgType::Ok,FText::FromString(TEXT("无法加载选中的骨骼，资产可能已损坏或被删除！")));
		return FReply::Handled();
	}

	// 将正确加载的骨骼赋给导入设置
	ImportUI->Skeleton = TargetSkeleton;

	// 4. 构建批量导入任务队列
	TArray<UAssetImportTask*> ImportTasks;

	for (const FString& SourceFilePath : SelectedFilesPaths)
	{
		FString BaseFilename = FPaths::GetBaseFilename(SourceFilePath);

		FString FinalName = BaseFilename;
		if (!StrToDelete.IsEmpty())
		{
			FinalName = BaseFilename.Replace(*StrToDelete, *StrToReplace);
		}

		// 创建单个资产导入任务
		UAssetImportTask* Task = NewObject<UAssetImportTask>();
		Task->Filename = SourceFilePath;          // 电脑上的绝对路径
		Task->DestinationPath = DestPath;         // 引擎里的路径 (/Game/xxx)
		Task->DestinationName = FinalName;        // 最终改好的名字
		Task->bAutomated = true;                  // 【核心】自动化模式，坚决不弹窗
		Task->bSave = true;                       // 导入后自动保存
		Task->Options = ImportUI;                 // 塞入我们刚才配好的 FBX 设置

		ImportTasks.Add(Task);
	}

	// 4. 执行大本营：呼叫 AssetTools 模块执行任务列队
	FAssetToolsModule& AssetToolsModule = FModuleManager::GetModuleChecked<FAssetToolsModule>("AssetTools");
	AssetToolsModule.Get().ImportAssetTasks(ImportTasks);

	// 5. 收尾工作
	SelectedFilesPaths.Empty();
	FilePathDisplayBox->SetText(FText::FromString(TEXT("导入完成！")));
	FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(TEXT("批量导入完成！请查看内容浏览器。")));

	return FReply::Handled();
}

void SBatchAnimImporter::OnSkeletonSelected(const struct FAssetData& AssetData)
{
	//
	if (AssetData.IsValid())
	{
		SelectedSkeletonPath = AssetData.GetSoftObjectPath().ToString();
	}
	else
	{
		SelectedSkeletonPath.Empty();
	}
}

FString SBatchAnimImporter::GetSelectedSkeletonPath() const
{
	return SelectedSkeletonPath;
}


