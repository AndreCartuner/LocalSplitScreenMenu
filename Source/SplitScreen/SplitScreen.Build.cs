// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class SplitScreen : ModuleRules
{
	public SplitScreen(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"CommonUI", 
			"CommonInput",
			"Slate", 
			"SlateCore",
			"ApplicationCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] {  });
	}
}