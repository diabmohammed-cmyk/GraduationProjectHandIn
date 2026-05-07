// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class CoffeeShopGame : ModuleRules
{
	public CoffeeShopGame(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"GOAPSystem",
			 "Slate",
			 "SlateCore",
		});

        if (Target.bBuildEditor == true)
        {
            PrivateDependencyModuleNames.AddRange(new string[] { "UnrealEd" });
        }

        PublicDependencyModuleNames.AddRange(new string[] {
                                                                "Core",
                                                                "CoreUObject",
                                                                "Engine",
                                                                "InputCore",
                                                                "EnhancedInput",
                                                                "AIModule",
                                                                "DeveloperSettings",
                                                                "OnlineSubsystemSteam",
                                                                "OnlineSubsystem",
                                                                "Niagara",
                                                                "NavigationSystem",
                                                                "ProceduralMeshComponent",
                                                                "GameplayTags",
                                                                "TrackSystem",
                                                                "GOAPSystem",
                                                                "UMG",
                                                                "Wwise",
                                                                "AkAudio",
                                                                "EventSystem",
                                                                "ShopSystem",
                                                                "SmartObjectsModule",
                                                                "GameplayBehaviorSmartObjectsModule"
        });
    }
}
