using UnrealBuildTool;
using System.Collections.Generic;
public class BloodAndIronTarget : TargetRules
{
    public BloodAndIronTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("BloodAndIron");
    }
}
