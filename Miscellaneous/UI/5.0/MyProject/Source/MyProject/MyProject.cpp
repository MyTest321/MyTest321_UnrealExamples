// Copyright Epic Games, Inc. All Rights Reserved.

#include "MyProject.h"
#include "Modules/ModuleManager.h"

#if WITH_EDITOR
	#include "Interfaces/IMainFrameModule.h"
#endif // WITH_EDITOR

#define LOCTEXT_NAMESPACE "MyProject_Module"
DEFINE_LOG_CATEGORY(LogMyProject_Module);

class MyProject_Module : public IModuleInterface
{
	using ThisClass = MyProject_Module;

public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
#if WITH_EDITOR
	void OnEditorStartup();
	void OnEditorMainFrameStartup();
#endif // WITH_EDITOR
};

inline void MyProject_Module::StartupModule()
{
#if WITH_EDITOR
	OnEditorStartup();
#endif // WITH_EDITOR
}

#if WITH_EDITOR
void MyProject_Module::OnEditorStartup()
{
	IMainFrameModule& MainFrameModule = IMainFrameModule::Get();
	if (MainFrameModule.IsWindowInitialized())
	{
		OnEditorMainFrameStartup();
	}
	else
	{
		MainFrameModule.OnMainFrameCreationFinished().AddLambda(
			[this](TSharedPtr<SWindow> InRootWindow, bool bIsRunningStartupDialog) {
				OnEditorMainFrameStartup();
			}
        );
	}
}

void MyProject_Module::OnEditorMainFrameStartup()
{
	MyConsole::SetVar(L"t.MaxFPS", 60); // limit the fps to avoid burning my GPU in editor during development
	MyConsole::EditorCmd(L"stat fps"); // show fps
}
#endif // WITH_EDITOR

void MyProject_Module::ShutdownModule()
{
}

#undef LOCTEXT_NAMESPACE

//IMPLEMENT_PRIMARY_GAME_MODULE( FDefaultGameModuleImpl, MyProject, "MyProject" );
IMPLEMENT_PRIMARY_GAME_MODULE(MyProject_Module, MyProject, "MyProject");
 