# Blood & Iron — Unreal Engine Edition

Separate Unreal Engine 5 C++ edition, alongside the Godot project at the repository root.

## Requirements

- Unreal Engine 5.4 or newer (5.5 project association)
- Visual Studio 2022 with **Game development with C++** and Windows SDK

## Open

Open `BloodAndIron.uproject` in Unreal Editor, let Unreal generate project files, build the `BloodAndIronEditor` target, and press Play. The module contains a native combat component and input hooks. Create an Arena level in the editor and assign `ABIAGameMode`; the project descriptor starts in the editor's default level until one is created.

Controls in the combat arena: WASD move, left mouse strike, right mouse guard, Q read and counter, R swap between Guandao and Zhan Ma Dao, Escape retreat.

## Build from PowerShell

```powershell
& "C:\Program Files\Epic Games\UE_5.5\Engine\Build\BatchFiles\Build.bat" BloodAndIronEditor Win64 Development "$PWD\BloodAndIron.uproject" -WaitMutex
```

Change the path to your installed Unreal version. Unreal Engine is not bundled. The gameplay code is an initial playable slice, not the full campaign. Create a level and player start in Unreal Editor before packaging a standalone build.
