# Blood & Iron — Unreal Engine Edition

This is a separate Unreal Engine 5 C++ edition. It coexists with the Godot edition at the repository root.

## Requirements

- Unreal Engine 5.4 or newer (5.5 recommended)
- Visual Studio 2022 with the **Game development with C++** workload and Windows SDK
- Git LFS for Unreal binary assets when adding art or audio

## Open and run

1. In Unreal Editor, choose **Open Project** and select `BloodAndIron.uproject` in this directory.
2. Allow Unreal to generate Visual Studio project files if prompted.
3. Build the `BloodAndIronEditor` target from Visual Studio or the Unreal Editor.
4. Press **Play**. The native C++ arena mode is available as a first playable slice.

## Build from a Developer PowerShell

```powershell
& "C:\Program Files\Epic Games\UE_5.5\Engine\Build\BatchFiles\Build.bat" BloodAndIronEditor Win64 Development "$PWD\BloodAndIron.uproject" -WaitMutex
```

Adjust the engine path to match your installed Unreal version. Unreal Engine is not bundled with this repository.
