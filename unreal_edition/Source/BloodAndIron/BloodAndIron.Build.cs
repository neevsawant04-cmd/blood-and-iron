using UnrealBuildTool;
public class BloodAndIron : ModuleRules
{
    public BloodAndIron(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        CppStandard = CppStandardVersion.Cpp20;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "UMG", "Slate", "SlateCore", "Json", "JsonUtilities" });
        PrivateDependencyModuleNames.AddRange(new[] { "Projects", "DeveloperSettings" });
        if (Target.bBuildEditor) PrivateDependencyModuleNames.Add("UnrealEd");
        PublicDefinitions.Add("BIA_ENABLE_DETERMINISTIC_COMBAT=1");
    }
}
