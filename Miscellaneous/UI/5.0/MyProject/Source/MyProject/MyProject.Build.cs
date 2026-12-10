// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.IO;

public class MyProject : ModuleRules
{
	public MyProject(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PrivatePCHHeaderFile = "MyProject-pch.h";

		PublicDependencyModuleNames.AddRange(new string[] {
			//-- external --
			"fmt"

			// EnhancedInput Not Default in UE 5.0:
				// Open Edit > Project Settings.
				// Go to Engine > Input and find Default Classes.
				// Set Default Input Component Class to EnhancedInputComponent.
				// Set Default Player Input Class to EnhancedPlayerInput.
			, "EnhancedInput"

			// --- UMG / Slate ---
			, "Slate"
			, "SlateCore"
			, "UMG"
			// --- Default ---
			, "Core"
			, "CoreUObject"
			, "Engine"
			, "InputCore"
			, "HeadMountedDisplay"
		});

		PublicIncludePaths.AddRange(
			new string[] {
				Path.Combine(ModuleDirectory, "MyLib")

				// --- UI ---	
				, Path.Combine(ModuleDirectory, "UI")
				, Path.Combine(ModuleDirectory, "UI/MyShop")
				, Path.Combine(ModuleDirectory, "UI/MyStartupModal")
			}
		);

		if (Target.bBuildEditor == true) {
			PrivateDependencyModuleNames.AddRange(new string[] {
				"UnrealEd"
				, "MainFrame"
			});
		}
	}
}
