using UnrealBuildTool;
public class SentinelArenaTarget : TargetRules {
 public SentinelArenaTarget(TargetInfo Target) : base(Target) {
  Type = TargetType.Game; DefaultBuildSettings = BuildSettingsVersion.V5;
  ExtraModuleNames.Add("SentinelArena");
 }
}
