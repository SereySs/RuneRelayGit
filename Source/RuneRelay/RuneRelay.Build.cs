// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class RuneRelay : ModuleRules
{
	public RuneRelay(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"RuneRelay",
			"RuneRelay/Variant_Platforming",
			"RuneRelay/Variant_Platforming/Animation",
			"RuneRelay/Variant_Combat",
			"RuneRelay/Variant_Combat/AI",
			"RuneRelay/Variant_Combat/Animation",
			"RuneRelay/Variant_Combat/Gameplay",
			"RuneRelay/Variant_Combat/Interfaces",
			"RuneRelay/Variant_Combat/UI",
			"RuneRelay/Variant_SideScrolling",
			"RuneRelay/Variant_SideScrolling/AI",
			"RuneRelay/Variant_SideScrolling/Gameplay",
			"RuneRelay/Variant_SideScrolling/Interfaces",
			"RuneRelay/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
