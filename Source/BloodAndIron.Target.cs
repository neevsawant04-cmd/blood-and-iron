using UnrealBuildTool;
using System.Collections.Generic;

public class BloodAndIronTarget : TargetRules
{
    public BloodAndIronTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("BloodAndIron");
    }
}
