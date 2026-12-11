#include "SentinelRules.h"
#include "Misc/AutomationTest.h"
#if WITH_DEV_AUTOMATION_TESTS
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSentinelRulesTest, "SentinelArena.Gameplay.StateTransitions", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FSentinelRulesTest::RunTest(const FString&) {
 auto State = [](float D, bool Visible, ESentinelState Prev, bool Disabled=false) {
  return SelectSentinelState(Disabled, Visible, D*D, 1800,2200,160,Prev);
 };
 TestTrue(TEXT("Outside acquisition radius remains idle"), State(1801,true,ESentinelState::Idle)==ESentinelState::Idle);
 TestTrue(TEXT("Visible target acquired at boundary"), State(1800,true,ESentinelState::Idle)==ESentinelState::Chase);
 TestTrue(TEXT("Hysteresis retains chased target"), State(2000,true,ESentinelState::Chase)==ESentinelState::Chase);
 TestTrue(TEXT("Beyond lose radius clears target"), State(2201,true,ESentinelState::Chase)==ESentinelState::Idle);
 TestTrue(TEXT("Attack at exact reach"), State(160,true,ESentinelState::Chase)==ESentinelState::Attack);
 TestTrue(TEXT("Outside reach returns to chase"), State(161,true,ESentinelState::Attack)==ESentinelState::Chase);
 TestTrue(TEXT("Occluded target cannot be attacked"), State(100,false,ESentinelState::Attack)==ESentinelState::Idle);
 TestTrue(TEXT("Disabled overrides visible close target"), State(10,true,ESentinelState::Attack,true)==ESentinelState::Disabled);
 return true;
}
#endif
