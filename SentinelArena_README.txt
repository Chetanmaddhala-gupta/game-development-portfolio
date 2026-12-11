# Sentinel Arena

An AI-assisted Unreal Engine 5.4 C++ portfolio sample created for Chetan Maddhala's application. This is a new technical sample, not a previously shipped game or evidence of professional Unreal experience.

## Gameplay
Reach the cylinder beacon and press E within 300 cm to disable the pursuing sentinel. WASD and mouse control the default floating pawn; Space/C move vertically. The sentinel detects visible players, chases them, attacks for 10 damage per second inside 160 cm, and stops at zero player health. Restart the game session to retry.

## Run
Install Unreal Engine 5.4 and Visual Studio 2022 with Desktop development with C++, Game development with C++, and a Windows SDK. Right-click SentinelArena.uproject, generate Visual Studio project files, then build SentinelArenaEditor (Development Editor / Win64). Open the project and Play. No downloaded assets or saved map are needed: the game mode creates the arena using Engine primitives.

Command line build (replace paths):
```
Engine/Build/BatchFiles/Build.bat SentinelArenaEditor Win64 Development -Project="C:/path/SentinelArena.uproject" -WaitMutex
```
Automation: run `Automation RunTests SentinelArena.Gameplay` in the Unreal Editor console. The state-transition test covers acquisition/loss boundaries, hysteresis, attack range, occlusion and disable precedence.

## Design and efficiency
- Cache the player using a weak pointer; reacquire safely if unavailable.
- Sense on a 0.1 second timer, keep frame-rate independent swept movement in Tick.
- Use squared distances for state selection; separate detect/loss radii prevent boundary oscillation.
- Recheck visibility and range immediately before damage; use a one-second attack cooldown.
- Disable both movement Tick and the sensing timer once the beacon activates.
- Isolate state decisions in a pure function for engine automation tests.

These are design choices, not measured performance claims. Profiling at scale remains future work.

## Blueprint integration
Create a Blueprint subclass of SentinelEnemy; DetectRadius, LoseRadius, AttackRadius and MoveSpeed are editable. Disable and Beacon Activate are BlueprintCallable. Clamp metadata protects basic editor values; lose radius is also clamped against detect radius at runtime. C++ owns the state logic; no Blueprint assets are included.

## Limits and review plan
Open-arena straight-line swept movement, no navigation/pathfinding; one local player; primitive art; floating pawn rather than a grounded character; no animations, networking, save system or packaged executable. Validate damage cooldown, beacon range and line of sight in Play mode. Add NavMesh + AIController, animation and measured Unreal Insights profiling before presenting this as a production system.

## Attribution
Code and documentation generated with AI assistance for this portfolio. Engine primitive assets belong to Epic and are referenced through the local Engine installation; they are not redistributed in the source ZIP. Chetan should build, review and extend this sample before discussing it as personal hands-on work.
