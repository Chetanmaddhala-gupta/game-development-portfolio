#pragma once
#include "CoreMinimal.h"
enum class ESentinelState : uint8 { Idle, Chase, Attack, Disabled };
// Pure decision function: testable independently of actors and rendering.
inline ESentinelState SelectSentinelState(bool bDisabled, bool bVisible,
 float DistanceSquared, float DetectRadius, float LoseRadius, float AttackRadius,
 ESentinelState Previous) {
 if (bDisabled) return ESentinelState::Disabled;
 const float Radius = Previous == ESentinelState::Idle ? DetectRadius : LoseRadius;
 if (!bVisible || DistanceSquared > FMath::Square(Radius)) return ESentinelState::Idle;
 return DistanceSquared <= FMath::Square(AttackRadius) ? ESentinelState::Attack : ESentinelState::Chase;
}
