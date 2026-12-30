using UnrealBuildTool;

public class WorldLife : ModuleRules
{
    public WorldLife(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core", "CoreUObject", "Engine", "InputCore", "NetCore"
        });
    }
}
