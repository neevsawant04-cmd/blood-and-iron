using UnrealBuildTool;
using System.Collections.Generic;
public class BloodAndIronTarget : TargetRules
{
    public BloodAndIronTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        ExtraModuleNames.Add("BloodAndIron");
    }
}
