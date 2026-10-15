// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ProjectStrider : ModuleRules
{
	public ProjectStrider(ReadOnlyTargetRules Target) : base(Target)
	{
		PrivateDependencyModuleNames.AddRange(new string[] { "AIModule" });
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "NavigationSystem", "UMG", "Niagara" });
	}
}
