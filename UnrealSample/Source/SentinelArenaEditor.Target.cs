using UnrealBuildTool;
public class SentinelArenaEditorTarget : TargetRules {
 public SentinelArenaEditorTarget(TargetInfo Target) : base(Target) {
  Type = TargetType.Editor; DefaultBuildSettings = BuildSettingsVersion.V5;
  ExtraModuleNames.Add("SentinelArena");
 }
}
