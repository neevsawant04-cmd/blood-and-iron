"""Build the C library using MSVC or a C compiler on PATH."""
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent
BUILD = ROOT / 'build'

def library_path():
    return BUILD / ('bai_core.dll' if sys.platform == 'win32' else 'libbai_core.dylib' if sys.platform == 'darwin' else 'libbai_core.so')

def msvc_environment():
    env = os.environ.copy()
    if shutil.which('cl', path=env.get('PATH')):
        return env
    finder = Path(env.get('PROGRAMFILES(X86)', 'C:/Program Files (x86)')) / 'Microsoft Visual Studio' / 'Installer' / 'vswhere.exe'
    if not finder.exists():
        return None
    result = subprocess.run([str(finder), '-utf8', '-latest', '-products', '*', '-requires', 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64', '-property', 'installationPath'], capture_output=True, encoding='utf-8-sig', errors='replace', check=True)
    install = result.stdout.strip()
    if not install:
        return None
    setup = Path(install) / 'VC' / 'Auxiliary' / 'Build' / 'vcvars64.bat'
    if not setup.is_file():
        raise RuntimeError(f'Visual Studio setup script is missing: {setup}. Install Desktop development with C++.')
    # cmd.exe parses quotes differently from the Windows C runtime. Run a
    # fixed-name script so installation paths with spaces stay intact.
    with tempfile.TemporaryDirectory(prefix='bai_build_') as directory:
        folder = Path(directory)
        script = folder / 'load_environment.cmd'
        log = folder / 'vcvars.log'
        script.write_bytes((
            '@echo off\r\n'
            'call "%BAI_VCVARS%" > "%BAI_VCLOG%" 2>&1\r\n'
            'if errorlevel 1 exit /b %errorlevel%\r\n'
            'echo __BAI_ENV_START__\r\n'
            'set\r\n'
        ).encode('ascii'))
        child_env = env.copy()
        child_env['BAI_VCVARS'] = str(setup)
        child_env['BAI_VCLOG'] = str(log)
        result = subprocess.run(
            ['cmd.exe', '/d', '/u', '/c', 'load_environment.cmd'],
            cwd=folder, env=child_env, capture_output=True,
            encoding='utf-16-le', errors='replace')
        if result.returncode or '__BAI_ENV_START__' not in result.stdout:
            detail = log.read_bytes() if log.exists() else b''
            encoding = 'utf-16-le' if b'\x00' in detail[:100] else 'mbcs'
            message = detail.decode(encoding, errors='replace').strip()[-1600:]
            raise RuntimeError('Visual Studio C++ setup failed. Check the Desktop development with C++ workload and Windows SDK.\n' + message)
    for line in result.stdout.split('__BAI_ENV_START__', 1)[1].splitlines():
        if '=' in line and not line.startswith('='):
            key, value = line.split('=', 1)
            for old_key in list(env):
                if old_key.upper() == key.upper():
                    del env[old_key]
            if key.upper() not in ('BAI_VCVARS', 'BAI_VCLOG'):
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
