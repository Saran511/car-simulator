using UnrealBuildTool;

public class UltimateDriveWorld : ModuleRules
{
	public UltimateDriveWorld(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"ChaosVehicles",
			"UMG",
			"CommonUI",
			"ModelViewViewModel",
			"HTTP",
			"Json",
			"JsonUtilities"
		});
	}
}
