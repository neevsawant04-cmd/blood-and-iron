"""Open the Unreal project, optionally compiling its editor module first."""
import argparse
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parent
PROJECT = ROOT / 'BloodAndIron.uproject'


def find_engine():
    candidates = []
    if os.environ.get('UNREAL_ENGINE_ROOT'):
        candidates.append(Path(os.environ['UNREAL_ENGINE_ROOT']))
    manifest = Path(os.environ.get('PROGRAMDATA', 'C:/ProgramData')) / 'Epic' / 'UnrealEngineLauncher' / 'LauncherInstalled.dat'
    if manifest.is_file():
        import json
        try:
            entries = json.loads(manifest.read_text(encoding='utf-8-sig')).get('InstallationList', [])
            candidates.extend(Path(e['InstallLocation']) for e in reversed(entries)
                              if e.get('AppName', '').startswith('UE_') and e.get('InstallLocation'))
        except (OSError, ValueError, KeyError):
            pass
    for path in candidates:
        if (path / 'Engine' / 'Binaries' / 'Win64' / 'UnrealEditor.exe').is_file():
            return path
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--engine', type=Path, help='Unreal installation folder containing Engine')
    parser.add_argument('--build', action='store_true', help='Compile the editor module before opening')
    args = parser.parse_args()
    if sys.platform != 'win32':
        parser.error('This launcher currently supports Windows.')
    engine = args.engine or find_engine()
    if not engine:
        if args.build:
            parser.error('Specify --engine with your Unreal installation folder.')
        os.startfile(str(PROJECT))
        return
    editor = engine / 'Engine' / 'Binaries' / 'Win64' / 'UnrealEditor.exe'
    build = engine / 'Engine' / 'Build' / 'BatchFiles' / 'Build.bat'
    if not editor.is_file() or not build.is_file():
        parser.error('The selected folder does not contain a Windows Unreal Engine installation.')
    if args.build:
        # Keep paths with spaces out of the cmd.exe argument quoting layer.
        env = os.environ.copy()
        env['BAI_BUILD_BAT'] = f'"{build.resolve()}"'
        env['BAI_PROJECT_ARG'] = f'"-Project={PROJECT}"'
        result = subprocess.run(['cmd.exe', '/d', '/c', 'call', '%BAI_BUILD_BAT%',
                                 'BloodAndIronEditor', 'Win64', 'Development',
                                 '%BAI_PROJECT_ARG%', '-WaitMutex'], env=env)
        if result.returncode:
            return result.returncode
    subprocess.Popen([str(editor.resolve()), str(PROJECT)])
    return 0


if __name__ == '__main__':
    sys.exit(main())
