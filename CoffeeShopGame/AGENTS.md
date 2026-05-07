# AGENTS.md

## Project at a glance
- Unreal Engine 5.6 C++ project (`CoffeeShopGame.uproject`, `CoffeeShopGame.sln`), with both runtime and editor modules.
- Primary game module is `CoffeeShopGame`; additional runtime modules are `GOAPSystem`, `EventSystem`, `ShopSystem`, `TrackSystem` (`CoffeeShopGame.uproject`).
- Editor-side extensions live in `EditorUtilityWidgetExtension`, `TrackSystemVisualizer`, and `EventSystemEditor`.

## Architecture and boundaries
- Treat modules as hard boundaries; add dependencies in `*.Build.cs` before cross-module includes.
- `CoffeeShopGame` orchestrates gameplay systems and depends on `GOAPSystem`, `EventSystem`, `ShopSystem`, `TrackSystem` (`Source/CoffeeShopGame/CoffeeShopGame.Build.cs`).
- `GOAPSystem` owns AI planning/pooling/network authority patterns (`Source/GOAPSystem/Managers/AIManager.h`, `Source/GOAPSystem/Managers/AIManager.cpp`).
- `EventSystem` owns time-driven event triggering and announcer broadcasting (`Source/EventSystem/Public/EventSubsystem.h`, `Source/EventSystem/Private/EventSubsystem.cpp`).
- `CoffeeShopGameInstance` wires subsystem startup and data assets at boot (`Source/CoffeeShopGame/Private/Core/Framework/GameModesStatesInstances/CoffeeShopGameInstance.cpp`).

## Runtime patterns to follow
- Prefer Subsystems for orchestration (`UWorldSubsystem`, `UGameInstanceSubsystem`, `UTickableWorldSubsystem`).
- Project convention: data/config comes from `UDeveloperSettings` static getters, e.g. `UEventSystemSetting::GetEventSettings()` and `UAIManagerSettings::Get()`.
- Networking in GOAP manager is server-authoritative; client calls often forward through RPC bridge (`ForwardToAuthorityIfClient` in `AIManager.cpp`).
- Gameplay tags are first-class data contracts; keep tags/redirects in `Config/DefaultGameplayTags.ini` aligned with code/data assets.

## Build, run, and debug workflow (Windows)
- Open `CoffeeShopGame.sln` and use `Development Editor | Win64` for normal editor iteration.
- `CoffeeShopGameEditor.Target.cs` includes extra modules (`CoffeeShopGame`, `GOAPSystem`, `ShopSystem`), so editor builds can compile module changes together.
- If regenerating project files from CLI, use Unreal Build Tool from your UE 5.6 install (path in `.sln` points to `Program Files/Epic Games/UE_5.6`).
- No C++ automation tests were found (`IMPLEMENT_SIMPLE_AUTOMATION_TEST`/spec patterns absent); validation is primarily in-editor/PIE and map-based test content (`Content/Tests`).

## Project-specific gotchas
- `Config/DefaultEngine.ini` currently contains unresolved merge conflict markers (`<<<<<<<`, `=======`, `>>>>>>>`); avoid broad automated rewrites there.
- Steam networking is enabled and configured (`DefaultPlatformService=Steam`, Steam net driver in `Config/DefaultEngine.ini`); multiplayer behavior depends on that config.
- Many `CoreRedirects` exist in `Config/DefaultEngine.ini`; renaming/removing reflected symbols without redirects can break existing assets.
- Some source paths include spaces (example: `Systems/Interaction System/...`); preserve exact include strings and file locations.

## Integrations and external dependencies
- Online stack: `OnlineSubsystem`, `OnlineSubsystemSteam`, `SteamSockets` (`CoffeeShopGame.uproject`, `Config/DefaultEngine.ini`, `Plugins/MultiplayerSessions/MultiplayerSessions.uplugin`).
- Audio stack: `Wwise`/`AkAudio` dependencies declared in main game module (`Source/CoffeeShopGame/CoffeeShopGame.Build.cs`) plus Wwise plugins under `Plugins/Wwise*`.
- Editor-only tooling modules depend on UnrealEd/GraphEditor/ToolMenus; keep runtime code out of editor modules (`Source/EventSystemEditor/EventSystemEditor.Build.cs`, `Source/TrackSystemVisualizer/TrackSystemVisualizer.Build.cs`).

