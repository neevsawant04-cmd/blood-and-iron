# Blood & Iron — Python and C edition

A standalone desktop prototype. Python provides the Tk interface and save system. A C library resolves turn based sparring and stamina. No game engine is required.

## Windows setup

Install Python 3.10 or newer with Tk support and a C compiler. Visual Studio's Game development with C++ or Desktop development with C++ workload provides MSVC. The build script detects a standard Visual Studio installation through `vswhere`.

Open PowerShell in this directory and run

```powershell
py run.py
```

The first launch builds the C library in `build/`. You can build it separately with `py build.py`. If `py` is unavailable, use `python` instead. GCC or Clang on PATH also works. On macOS and Linux use `python3 run.py` with Tk and a C compiler installed.

## Playing

Create a fighter or continue a saved journey. Choose Strike, Guard, Focus, or Retreat, or press keys 1 through 4. Each action advances a turn. A win awards experience and advances the round. A loss or retreat allows another attempt. Saves are written after each action to `saves/journey.json` with a backup and checksum.

## Scope

This is an original standalone prototype. It has a simple illustrated arena and turn based combat. The larger world, animated characters, full style progression, and other editions' advanced systems remain to be implemented.
