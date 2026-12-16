using UnrealBuildTool;
using System.Collections.Generic;
public class BloodAndIronEditorTarget : TargetRules
{
    public BloodAndIronEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        ExtraModuleNames.Add("BloodAndIron");
    }
}
