using UnrealBuildTool;
using System.Collections.Generic;

public class VisionCityTarget : TargetRules
{
    public VisionCityTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_3;
        ExtraModuleNames.Add("VisionCity");
    }
}
