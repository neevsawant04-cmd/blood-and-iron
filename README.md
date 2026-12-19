# Blood & Iron — Python, C and Unreal edition

## Unreal third-person prototype

Open `BloodAndIron.uproject` with Unreal Engine 5.9. The project generates a
3D courtyard, bamboo, halls, mountains and animated articulated characters
when you press **Play**. The camera, lighting and rendering use Unreal.
The C simulation is compiled into the Unreal module. A small C++ layer
connects it to Unreal's runtime. The Python desktop edition remains available
below.

On Windows you can launch through Python:

```cmd
py open_unreal.py
```

To specify an installation and compile before opening, use its actual path:

```cmd
py open_unreal.py --engine "C:\Program Files\Epic Games\UE_5.9" --build
```

Install Unreal Engine, Visual Studio with Desktop development with C++,
and a Windows SDK. If Unreal asks to rebuild modules, choose **Yes**.
Once the editor opens, press **Play**. Use WASD to move, the mouse to look,
Shift to sprint and Space to dodge. Approach the practice partner and use
E, Q or R to record practice actions. Press Esc to release the mouse.

The scene is generated at runtime and uses engine shapes. It is a playable
3D prototype. Production character models, motion-capture animation,
hand-authored levels, persistent Unreal saves and the full RPG world are
still needed for the original high-fidelity target. The Python OpenCL lab
remains separate from Unreal rendering.

## Standalone Python and C edition

Python provides the Tk interface and save system. A C library resolves turn based sparring and stamina. Optional OpenCL compute runs batches of simulations on compatible GPUs. This desktop mode requires no game engine.

## Windows setup

Install Python 3.10 or newer with Tk support and a C compiler. Visual Studio's Game development with C++ or Desktop development with C++ workload provides MSVC. The build script detects a standard Visual Studio installation through `vswhere`.

Open PowerShell in this directory and run

```powershell
py run.py
```

The first launch builds the C library in `build/`. You can build it separately with `py build.py`. If `py` is unavailable, use `python` instead. GCC or Clang on PATH also works. On macOS and Linux use `python3 run.py` with Tk and a C compiler installed.

## Playing

Create a fighter or continue a saved journey. Choose Strike, Guard, Focus, or Retreat, or press keys 1 through 4. Each action advances a turn. A win awards experience and advances the round. A loss or retreat allows another attempt. Saves are written after each action to `saves/journey.json` with a backup and checksum.

## GPU acceleration

Open **Simulation lab (GPU / CPU)** from the main menu. Automatic mode selects the first detected OpenCL GPU and falls back to the C CPU backend if GPU initialization or execution fails. You can select a detected GPU or the CPU explicitly. The lab reports the backend used, wins, average turns, and elapsed time.

The OpenCL backend can use NVIDIA, AMD, Intel, and other GPUs with a working OpenCL 1.2 driver. macOS provides a deprecated OpenCL framework, so availability depends on the device and OS. Install the GPU vendor's current driver if no GPU appears. A Vulkan-, CUDA-, or Metal-only driver without OpenCL support cannot run this backend.

The GPU runs independent batch simulations using the same C rules as the game. Interactive turns and the Tk interface remain CPU-based. Small batches may run faster on the CPU because GPU compilation and data transfer add overhead. GPU support depends on the installed driver and has not been verified on every device.

## Scope

This is an original standalone prototype. It has a simple illustrated arena and turn based combat. The larger world, animated characters, full style progression, and other editions' advanced systems remain to be implemented.
