using UnrealBuildTool;
using System.Collections.Generic;

public class VisionCityTarget : TargetRules
{
    public VisionCityTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        ExtraModuleNames.Add("VisionCity");
    }
}
