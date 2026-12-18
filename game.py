"""Native simulation bindings and persistent game state."""
import ctypes as c
import hashlib
import json
import os
from pathlib import Path
import secrets
from build import library_path, build, ROOT

class State(c.Structure):
    _fields_ = [('random_state', c.c_uint32)] + [(name, c.c_int32) for name in (
        'player_arm', 'player_core', 'player_leg', 'opponent_arm', 'opponent_core',
        'opponent_leg', 'round_number', 'experience', 'turns', 'status')]

def load_core():
    path = library_path()
    sources = [ROOT / 'native' / 'simulation.c', ROOT / 'native' / 'simulation.h']
    if not path.exists() or any(p.stat().st_mtime > path.stat().st_mtime for p in sources):
        build()
    core = c.CDLL(str(path))
    core.bai_state_size.restype = c.c_int32
    if core.bai_state_size() != c.sizeof(State):
        raise RuntimeError('The native library has an incompatible state layout. Rebuild it.')
    core.bai_start.argtypes = [c.POINTER(State), c.c_uint32]
    core.bai_start.restype = None
    core.bai_step.argtypes = [c.POINTER(State), c.c_int32]
    core.bai_step.restype = c.c_int32
    core.bai_next_round.argtypes = [c.POINTER(State)]
    core.bai_next_round.restype = c.c_int32
    return core

SAVE = ROOT / 'saves' / 'journey.json'

def new_state(core):
    state = State()
    core.bai_start(c.byref(state), secrets.randbits(32))
    return state

def encode(state):
    return {name: getattr(state, name) for name, _ in State._fields_}

def checksum(payload):
    raw = json.dumps(payload, sort_keys=True, separators=(',', ':')).encode('utf-8')
    return hashlib.sha256(raw).hexdigest()

def save_game(state, name, style):
    payload = {'version': 1, 'name': name, 'style': style, 'state': encode(state)}
    document = {'payload': payload, 'checksum': checksum(payload)}
    SAVE.parent.mkdir(exist_ok=True)
    temporary = SAVE.with_suffix('.tmp')
    temporary.write_text(json.dumps(document, indent=2), encoding='utf-8')
    read_save(temporary)
    if SAVE.exists():
        try:
            read_save(SAVE)
        except (ValueError, OSError, KeyError, TypeError):
            pass
        else:
            backup_temp = SAVE.with_suffix('.backup_tmp')
            backup_temp.write_bytes(SAVE.read_bytes())
            os.replace(backup_temp, SAVE.with_suffix('.bak'))
    os.replace(temporary, SAVE)

def read_save(path):
    document = json.loads(path.read_text(encoding='utf-8'))
    payload = document['payload']
    if payload['version'] != 1 or document['checksum'] != checksum(payload):
        raise ValueError('Save version or checksum is invalid.')
    values = payload['state']
    for name, _ in State._fields_:
        value = values[name]
        if type(value) is not int:
            raise ValueError('Invalid state value.')
        if name.endswith(('arm', 'core', 'leg')) and not 0 <= value <= 100:
            raise ValueError('Invalid stamina value.')
    if not 1 <= values['round_number'] <= 100000 or not 0 <= values['status'] <= 3 or not 1 <= values['random_state'] <= 0xffffffff:
        raise ValueError('Invalid state range.')
    if values['experience'] < 0 or values['turns'] < 0 or not isinstance(payload['name'], str) or not isinstance(payload['style'], str):
        raise ValueError('Invalid journey data.')
    return payload

def load_game():
    for path in (SAVE, SAVE.with_suffix('.bak')):
        try:
            payload = read_save(path)
            return State(**payload['state']), payload['name'], payload['style']
        except (OSError, ValueError, KeyError, TypeError):
            continue
    raise ValueError('No valid saved journey was found.')
