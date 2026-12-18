"""Build the C library using MSVC or a C compiler on PATH."""
import os
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parent
BUILD = ROOT / 'build'

def library_path():
    return BUILD / ('bai_core.dll' if sys.platform == 'win32' else 'libbai_core.dylib' if sys.platform == 'darwin' else 'libbai_core.so')

def msvc_environment():
    env = os.environ.copy()
    if shutil.which('cl', path=env.get('PATH')):
        return env
    finder = Path(env.get('ProgramFiles(x86)', r'C:\\Program Files (x86)')) / 'Microsoft Visual Studio' / 'Installer' / 'vswhere.exe'
    if not finder.exists():
        return None
    result = subprocess.run([str(finder), '-latest', '-products', '*', '-requires', 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64', '-property', 'installationPath'], capture_output=True, text=True, check=True)
    install = result.stdout.strip()
    if not install:
        return None
    setup = Path(install) / 'VC' / 'Auxiliary' / 'Build' / 'vcvars64.bat'
    result = subprocess.run(['cmd.exe', '/d', '/s', '/c', f'call "{setup}" >nul && set'], capture_output=True, text=True, check=True)
    for line in result.stdout.splitlines():
        if '=' in line and not line.startswith('='):
            key, value = line.split('=', 1)
            for old_key in list(env):
                if old_key.upper() == key.upper():
                    del env[old_key]
            env[key] = value
    return env

def build():
    BUILD.mkdir(exist_ok=True)
    source = str(ROOT / 'native' / 'simulation.c')
    output = str(library_path())
    env = msvc_environment() if sys.platform == 'win32' else None
    if env and shutil.which('cl', path=env.get('Path', env.get('PATH'))):
        compiler = shutil.which('cl', path=env.get('Path', env.get('PATH')))
        command = [compiler, '/nologo', '/O2', '/std:c11', '/LD', source, '/Fe:' + output]
    else:
        compiler = shutil.which('cc') or shutil.which('gcc') or shutil.which('clang')
        if not compiler:
            raise RuntimeError('Install a C compiler. On Windows use Visual Studio Game development with C++, or install GCC/Clang.')
        flags = ['-dynamiclib'] if sys.platform == 'darwin' else ['-shared']
        if sys.platform != 'win32':
            flags.append('-fPIC')
        command = [compiler, '-O2', '-std=c11', *flags, source, '-o', output]
        env = None
    subprocess.run(command, cwd=BUILD, env=env, check=True)
    return library_path()

if __name__ == '__main__':
    try:
        print(build())
    except (OSError, RuntimeError, subprocess.CalledProcessError) as exc:
        print(f'Build failed: {exc}', file=sys.stderr)
        sys.exit(1)
