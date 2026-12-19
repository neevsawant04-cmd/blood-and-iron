"""Cross-vendor OpenCL batch compute using the system GPU driver.

The kernel is built from the same C simulation used by the desktop game.
No vendor SDK or Python GPU package is required.
"""
import ctypes as c
import ctypes.util
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
HANDLE = c.c_void_p
UINT = c.c_uint32
INT = c.c_int32
SIZE = c.c_size_t
P = c.POINTER
GPU = 1 << 2
DEVICE_NAME = 0x102B
BUILD_LOG = 0x1183
WRITE_ONLY = 1 << 1

KERNEL = """
__kernel void run_batch(uint seed, int round_number, uint count,
                        __global int *results) {
    size_t i = get_global_id(0);
    if (i < count)
        results[i] = simulate_one(seed + (uint)i * 2654435761u, round_number);
}
"""


class OpenCL:
    def __init__(self):
        try:
            if sys.platform == 'win32':
                self.lib = c.WinDLL('OpenCL.dll', winmode=0x00000800)
            elif sys.platform == 'darwin':
                self.lib = c.CDLL('/System/Library/Frameworks/OpenCL.framework/OpenCL')
            else:
                self.lib = c.CDLL(ctypes.util.find_library('OpenCL') or 'libOpenCL.so.1')
        except OSError as exc:
            raise RuntimeError('OpenCL is unavailable. Install your GPU driver with OpenCL support.') from exc
        signatures = {
            'clGetPlatformIDs': (INT, [UINT, P(HANDLE), P(UINT)]),
            'clGetDeviceIDs': (INT, [HANDLE, c.c_uint64, UINT, P(HANDLE), P(UINT)]),
            'clGetDeviceInfo': (INT, [HANDLE, UINT, SIZE, HANDLE, P(SIZE)]),
            'clCreateContext': (HANDLE, [HANDLE, UINT, P(HANDLE), HANDLE, HANDLE, P(INT)]),
            'clCreateCommandQueue': (HANDLE, [HANDLE, HANDLE, c.c_uint64, P(INT)]),
            'clCreateProgramWithSource': (HANDLE, [HANDLE, UINT, P(c.c_char_p), P(SIZE), P(INT)]),
            'clBuildProgram': (INT, [HANDLE, UINT, P(HANDLE), c.c_char_p, HANDLE, HANDLE]),
            'clGetProgramBuildInfo': (INT, [HANDLE, HANDLE, UINT, SIZE, HANDLE, P(SIZE)]),
            'clCreateKernel': (HANDLE, [HANDLE, c.c_char_p, P(INT)]),
            'clCreateBuffer': (HANDLE, [HANDLE, c.c_uint64, SIZE, HANDLE, P(INT)]),
            'clSetKernelArg': (INT, [HANDLE, UINT, SIZE, HANDLE]),
            'clEnqueueNDRangeKernel': (INT, [HANDLE, HANDLE, UINT, P(SIZE), P(SIZE), P(SIZE), UINT, HANDLE, HANDLE]),
            'clEnqueueReadBuffer': (INT, [HANDLE, HANDLE, UINT, SIZE, SIZE, HANDLE, UINT, HANDLE, HANDLE]),
        }
        for kind in ('MemObject', 'Kernel', 'Program', 'CommandQueue', 'Context'):
            signatures['clRelease' + kind] = (INT, [HANDLE])
        try:
            for name, (result, args) in signatures.items():
                fn = getattr(self.lib, name)
                fn.restype, fn.argtypes = result, args
                setattr(self, name, fn)
        except AttributeError as exc:
            raise RuntimeError('The installed OpenCL runtime lacks required functions.') from exc

    @staticmethod
    def check(code, operation):
        if code != 0:
            raise RuntimeError(f'{operation} failed (OpenCL error {code}).')

    def devices(self):
        count = UINT()
        code = self.clGetPlatformIDs(0, None, c.byref(count))
        if code == -1001:
            return []
        self.check(code, 'Platform discovery')
        if not count.value:
            return []
        platforms = (HANDLE * count.value)()
        self.check(self.clGetPlatformIDs(count, platforms, None), 'Platform discovery')
        devices = []
        for platform in platforms:
            n = UINT()
            code = self.clGetDeviceIDs(platform, GPU, 0, None, c.byref(n))
            if code == -1:
                continue
            self.check(code, 'GPU discovery')
            if not n.value:
                continue
            ids = (HANDLE * n.value)()
            self.check(self.clGetDeviceIDs(platform, GPU, n, ids, None), 'GPU discovery')
            for device in ids:
                size = SIZE()
                self.check(self.clGetDeviceInfo(device, DEVICE_NAME, 0, None, c.byref(size)), 'GPU name')
                name = c.create_string_buffer(size.value)
                self.check(self.clGetDeviceInfo(device, DEVICE_NAME, size, name, None), 'GPU name')
                devices.append((platform, device, name.value.decode('utf-8', errors='replace')))
        return devices

    def run(self, index, seed, round_number, count):
        devices = self.devices()
        if not 0 <= index < len(devices):
            raise RuntimeError('The selected OpenCL GPU is unavailable.')
        platform, device, name = devices[index]
        device_ref = HANDLE(device)
        properties = (c.c_ssize_t * 3)(0x1084, platform, 0)  # CL_CONTEXT_PLATFORM
        resources = []
        err = INT()

        def own(handle, kind):
            self.check(err.value, 'Create ' + kind)
            if not handle:
                raise RuntimeError('Could not create ' + kind)
            resources.append((kind, handle))
            return handle

        try:
            context = own(self.clCreateContext(properties, 1, c.byref(device_ref), None, None, c.byref(err)), 'Context')
            queue = own(self.clCreateCommandQueue(context, device, 0, c.byref(err)), 'CommandQueue')
            header = (ROOT / 'native' / 'simulation.h').read_text(encoding='utf-8')
            source = (ROOT / 'native' / 'simulation.c').read_text(encoding='utf-8')
            source = source.replace('#include "simulation.h"', '')
            encoded = (header + '\n' + source + '\n' + KERNEL).encode('utf-8')
            source_pointer = c.c_char_p(encoded)
            length = SIZE(len(encoded))
            program = own(self.clCreateProgramWithSource(context, 1, c.byref(source_pointer),
                                                         c.byref(length), c.byref(err)), 'Program')
            code = self.clBuildProgram(program, 1, c.byref(device_ref), b'-cl-std=CL1.2', None, None)
            if code:
                size = SIZE()
                self.clGetProgramBuildInfo(program, device, BUILD_LOG, 0, None, c.byref(size))
                log = c.create_string_buffer(max(1, size.value))
                self.clGetProgramBuildInfo(program, device, BUILD_LOG, len(log), log, None)
                raise RuntimeError('GPU compilation failed: ' + log.value.decode('utf-8', errors='replace')[:1500])
            kernel = own(self.clCreateKernel(program, b'run_batch', c.byref(err)), 'Kernel')
            output = own(self.clCreateBuffer(context, WRITE_ONLY, count * c.sizeof(INT), None, c.byref(err)), 'MemObject')
            args = (UINT(seed), INT(round_number), UINT(count), HANDLE(output))
            for i, arg in enumerate(args):
                self.check(self.clSetKernelArg(kernel, i, c.sizeof(arg), c.byref(arg)), 'Set kernel argument')
            global_size = SIZE(count)
            self.check(self.clEnqueueNDRangeKernel(queue, kernel, 1, None, c.byref(global_size),
                                                  None, 0, None, None), 'Dispatch')
            results = (INT * count)()
            self.check(self.clEnqueueReadBuffer(queue, output, 1, 0, c.sizeof(results),
                                               results, 0, None, None), 'Read results')
            return results, name
        finally:
            for kind, handle in reversed(resources):
                getattr(self, 'clRelease' + kind)(handle)


def available_gpus():
    try:
        return [name for _, _, name in OpenCL().devices()]
    except RuntimeError:
        return []


def simulate_batch(core, seed, round_number, count, backend='auto'):
    if not 1 <= count <= 1_000_000 or not 1 <= round_number <= 100_000:
        raise ValueError('Invalid batch size or round number.')
    fallback = ''
    if backend != 'cpu':
        try:
            index = 0 if backend == 'auto' else int(backend)
            results, name = OpenCL().run(index, seed, round_number, count)
            return results, 'GPU: ' + name
        except (RuntimeError, OSError, ValueError) as exc:
            if backend != 'auto':
                raise
            fallback = ' (GPU unavailable or failed)'
    results = (INT * count)()
    core.bai_simulate_batch(UINT(seed), INT(round_number), INT(count), results)
    return results, 'CPU' + fallback


def bind_batch(core):
    core.bai_simulate_batch.argtypes = [UINT, INT, INT, P(INT)]
    core.bai_simulate_batch.restype = None
