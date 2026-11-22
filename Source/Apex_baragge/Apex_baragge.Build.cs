// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class Apex_baragge : ModuleRules
{
	public Apex_baragge(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PrivateDependencyModuleNames.Add("MoviePlayer");
        PublicDependencyModuleNames.AddRange(new[] { "EnhancedInput", "UMG", "RenderCore", "Slate", "SlateCore" });
        if (Target.bBuildEditor) PrivateDependencyModuleNames.AddRange(new[] { "UnrealEd", "UMGEditor", "AssetRegistry", "BlueprintGraph" });
	
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore" });

        PrivateDependencyModuleNames.AddRange(new string[]
        {
            "UMG", "RenderCore",
            "SlateCore"
        });

        PublicDependencyModuleNames.AddRange(new string[]
        { 
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "NavigationSystem"
        });

        foreach (string RequiredModule in new[] { "Niagara", "NavigationSystem", "AIModule" })
        {
            if (!PublicDependencyModuleNames.Contains(RequiredModule))
            {
                PublicDependencyModuleNames.Add(RequiredModule);
            }
        }

        // Uncomment if you are using Slate UI
        // PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

        // Uncomment if you are using online features
        // PrivateDependencyModuleNames.Add("OnlineSubsystem");

        // To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
    }
}
