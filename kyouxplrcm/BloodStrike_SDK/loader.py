sync_attrs = {}
REGISTER_UPDATES = []

import sys, traceback, time, os
import socket
import json
import threading


from gclient.framework.entities.space import Space
from gclient.framework.util.story_tick import StoryTick, StoryTickComponent


_original_clear_all_story_tick = StoryTickComponent.ClearAllStoryTick


def story_tick_clear_hook(self):
    try:
        _original_clear_all_story_tick(self)

        for update in REGISTER_UPDATES:
            if hasattr(update, "frame_count"):
                delattr(update, "frame_count")
            if hasattr(update, "last_space_id"):
                delattr(update, "last_space_id")
            if hasattr(update, "round_num"):
                delattr(update, "round_num")

        for update in REGISTER_UPDATES:
            try:
                StoryTick._instance.Add(update, 120)
            except Exception as e:
                pass

    except Exception as e:
        import traceback

        traceback.print_exc()


StoryTickComponent.ClearAllStoryTick = story_tick_clear_hook

UDP_IP = "127.0.0.1"
UDP_PORT_ENTITIES = 8888
UDP_PORT_AIM = 8889

udp_entities_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
udp_aim_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)


def send_entities_udp(entities_data):
    try:
        message = json.dumps(entities_data) + "\n"
        udp_entities_socket.sendto(message.encode(), (UDP_IP, UDP_PORT_ENTITIES))
    except Exception as e:
        pass


def send_aim_target_udp(target_data):
    try:
        message = json.dumps(target_data) + "\n"
        udp_aim_socket.sendto(message.encode(), (UDP_IP, UDP_PORT_AIM))
    except Exception as e:
        pass


import inspect


def represent(obj, detailed=True):
    if isinstance(obj, type):
        if obj.__module__ != "builtins":
            return f"{obj.__module__}.{obj.__qualname__}"
    else:
        cls = type(obj)
        if (
            getattr(obj, "__module__", "builtins") != "builtins"
            and cls.__repr__ == object.__repr__
        ):
            return f"{(getattr(cls, '__module__', '') + '.') if detailed else ''}{cls.__name__}({hex(id(obj))})"

    try:
        return repr(obj)
    except:
        return f"{(getattr(cls, '__module__', '') + '.') if detailed else ''}{cls.__name__}({hex(id(obj))})"


def irepr(*args, **kwargs):
    sargs = (
        ([represent(args[0], False)] + [represent(a) for a in args[1:]]) if args else []
    )
    return ", ".join(sargs + [f"{k}={represent(v)}" for k, v in kwargs.items()])


import functools

from typing import Union


def HOOK(clazz, bLog: Union[int, bool] = True, _name=None):
    def decorator(func, _name=_name):
        name = func.__name__
        _name = _name or "_" + name

        original = getattr(clazz, name, None)
        setattr(clazz, _name, original)

        import functools

        @functools.wraps(original)
        def wrapper(*args, **kwargs):
            try:
                if bLog:
                    pass

                result = func(*args, **kwargs)

                if bLog:
                    pass
                return result
            except:
                print(__import__("traceback").format_exc())

        setattr(clazz, name, wrapper)
        return func

    return decorator


def TRY(_func=None, *, bLog=False):
    def decorator(original):
        @functools.wraps(original)
        def wrapper(*args, **kwargs):
            try:
                if bLog:
                    pass

                result = original(*args, **kwargs)

                if bLog:
                    pass
                return result
            except Exception:
                print(__import__("traceback").format_exc())

        return wrapper

    return decorator(_func) if _func else decorator


def igetattr(*_, **__):
    try:
        return getattr(*_, **__)
    except:
        return "igetattr.error"


def idir(obj):
    return {k: igetattr(obj, k, "undefined") for k in dir(obj)}


def normalize(x, y, z):
    mag = (x**2 + y**2 + z**2) ** 0.5
    epsilon = 1e-8

    if mag < epsilon:
        return (x, y, z)

    return (x / mag, y / mag, z / mag)


def Distance(a, b):
    dx = b[0] - a[0]
    dy = b[1] - a[1]
    dz = b[2] - a[2]
    return (dx**2 + dy**2 + dz**2) ** 0.5


def v2Distance(a, b):
    dx = b[0] - a[0]
    dy = b[1] - a[1]
    return (dx**2 + dy**2) ** 0.5


from gshare.formula import Distance2D, Normalize2D
from gshare.formula import Distance3D, Normalize3D


class Vector2:
    def __init__(self, x: float = 0, y: float = 0):
        self.x = float(x)
        self.y = float(y)

    def __getitem__(self, key):
        if key in (0, -2):
            return self.x
        elif key in (1, -1):
            return self.y
        else:
            raise IndexError(f"Vector2 index out of range {key=}")

    def __setitem__(self, key, value):
        if key in (0, -2):
            self.x = float(value)
        elif key in (1, -1):
            self.y = float(value)
        else:
            raise IndexError(f"Vector2 index out of range {key=}")

    def __repr__(self):
        return f"Vector2({self.x}, {self.y})"

    def __add__(self, other):
        if isinstance(other, Vector2):
            return Vector2(self.x + other.x, self.y + other.y)
        elif isinstance(other, tuple) and len(other) == 2:
            return Vector2(self.x + other[0], self.y + other[1])
        elif isinstance(other, (int, float)):
            return Vector2(self.x + other, self.y + other)
        else:
            raise TypeError(f"Cannot add Vector2 and {type(other)}")

    def __radd__(self, other):
        return self.__add__(other)

    def __sub__(self, other):
        if isinstance(other, Vector2):
            return Vector2(self.x - other.x, self.y - other.y)
        elif isinstance(other, tuple) and len(other) == 2:
            return Vector2(self.x - other[0], self.y - other[1])
        elif isinstance(other, (int, float)):
            return Vector2(self.x - other, self.y - other)
        else:
            raise TypeError(f"Cannot subtract {type(other)} from Vector2")

    def __rsub__(self, other):
        if isinstance(other, tuple) and len(other) == 2:
            return Vector2(other[0] - self.x, other[1] - self.y)
        elif isinstance(other, (int, float)):
            return Vector2(other - self.x, other - self.y)
        else:
            raise TypeError(f"Cannot subtract Vector2 from {type(other)}")

    def __mul__(self, other):
        if isinstance(other, Vector2):
            return Vector2(self.x * other.x, self.y * other.y)
        elif isinstance(other, tuple) and len(other) == 2:
            return Vector2(self.x * other[0], self.y * other[1])
        elif isinstance(other, (int, float)):
            return Vector2(self.x * other, self.y * other)
        else:
            raise TypeError(f"Cannot multiply Vector2 and {type(other)}")

    def __rmul__(self, other):
        return self.__mul__(other)

    def __truediv__(self, other):
        if isinstance(other, Vector2):
            if other.x == 0 or other.y == 0:
                raise ZeroDivisionError("Division by zero in Vector2")
            return Vector2(self.x / other.x, self.y / other.y)
        elif isinstance(other, tuple) and len(other) == 2:
            if 0 in other:
                raise ZeroDivisionError("Division by zero in Vector2")
            return Vector2(self.x / other[0], self.y / other[1])
        elif isinstance(other, (int, float)):
            if other == 0:
                raise ZeroDivisionError("Division by zero in Vector2")
            return Vector2(self.x / other, self.y / other)
        else:
            raise TypeError(f"Cannot divide Vector2 by {type(other)}")

    def __rtruediv__(self, other):
        if isinstance(other, tuple) and len(other) == 2:
            if self.x == 0 or self.y == 0:
                raise ZeroDivisionError("Division by zero in Vector2")
            return Vector2(other[0] / self.x, other[1] / self.y)
        elif isinstance(other, (int, float)):
            if self.x == 0 or self.y == 0:
                raise ZeroDivisionError("Division by zero in Vector2")
            return Vector2(other / self.x, other / self.y)
        else:
            raise TypeError(f"Cannot divide {type(other)} by Vector2")

    def __neg__(self):
        return Vector2(-self.x, -self.y)

    def __eq__(self, other):
        if not isinstance(other, Vector2):
            return False
        return self.x == other.x and self.y == other.y

    def __ne__(self, other):
        return not self.__eq__(other)

    def __iter__(self):
        yield self.x
        yield self.y


class Vector3:
    def __init__(self, x: float = 0, y: float = 0, z: float = 0):
        self.x = float(x)
        self.y = float(y)
        self.z = float(z)

    def __getitem__(self, key):
        if key in (0, -3):
            return self.x
        elif key in (1, -2):
            return self.y
        elif key in (2, -1):
            return self.z
        else:
            raise IndexError("Vector3 index out of range")

    def __setitem__(self, key, value):
        if key in (0, -3):
            self.x = float(value)
        elif key in (1, -2):
            self.y = float(value)
        elif key in (2, -1):
            self.z = float(value)
        else:
            raise IndexError("Vector3 index out of range")

    def __repr__(self):
        return f"Vector3({self.x}, {self.y}, {self.z})"

    def __add__(self, other):
        if isinstance(other, Vector3):
            return Vector3(self.x + other.x, self.y + other.y, self.z + other.z)
        elif isinstance(other, tuple) and len(other) == 3:
            return Vector3(self.x + other[0], self.y + other[1], self.z + other[2])
        elif isinstance(other, (int, float)):
            return Vector3(self.x + other, self.y + other, self.z + other)
        else:
            raise TypeError(f"Cannot add Vector3 and {type(other)}")

    def __radd__(self, other):
        return self.__add__(other)

    def __sub__(self, other):
        if isinstance(other, Vector3):
            return Vector3(self.x - other.x, self.y - other.y, self.z - other.z)
        elif isinstance(other, tuple) and len(other) == 3:
            return Vector3(self.x - other[0], self.y - other[1], self.z - other[2])
        elif isinstance(other, (int, float)):
            return Vector3(self.x - other, self.y - other, self.z - other)
        else:
            raise TypeError(f"Cannot subtract {type(other)} from Vector3")

    def __rsub__(self, other):
        if isinstance(other, tuple) and len(other) == 3:
            return Vector3(other[0] - self.x, other[1] - self.y, other[2] - self.z)
        elif isinstance(other, (int, float)):
            return Vector3(other - self.x, other - self.y, other - self.z)
        else:
            raise TypeError(f"Cannot subtract Vector3 from {type(other)}")

    def __mul__(self, other):
        if isinstance(other, Vector3):
            return Vector3(self.x * other.x, self.y * other.y, self.z * other.z)
        elif isinstance(other, tuple) and len(other) == 3:
            return Vector3(self.x * other[0], self.y * other[1], self.z * other[2])
        elif isinstance(other, (int, float)):
            return Vector3(self.x * other, self.y * other, self.z * other)
        else:
            raise TypeError(f"Cannot multiply Vector3 and {type(other)}")

    def __rmul__(self, other):
        return self.__mul__(other)

    def __truediv__(self, other):
        if isinstance(other, Vector3):
            if other.x == 0 or other.y == 0 or other.z == 0:
                raise ZeroDivisionError("Division by zero in Vector3")
            return Vector3(self.x / other.x, self.y / other.y, self.z / other.z)
        elif isinstance(other, tuple) and len(other) == 3:
            if 0 in other:
                raise ZeroDivisionError("Division by zero in Vector3")
            return Vector3(self.x / other[0], self.y / other[1], self.z / other[2])
        elif isinstance(other, (int, float)):
            if other == 0:
                raise ZeroDivisionError("Division by zero in Vector3")
            return Vector3(self.x / other, self.y / other, self.z / other)
        else:
            raise TypeError(f"Cannot divide Vector3 by {type(other)}")

    def __rtruediv__(self, other):
        if isinstance(other, tuple) and len(other) == 3:
            if self.x == 0 or self.y == 0 or self.z == 0:
                raise ZeroDivisionError("Division by zero in Vector3")
            return Vector3(other[0] / self.x, other[1] / self.y, other[2] / self.z)
        elif isinstance(other, (int, float)):
            if self.x == 0 or self.y == 0 or self.z == 0:
                raise ZeroDivisionError("Division by zero in Vector3")
            return Vector3(other / self.x, other / self.y, other / self.z)
        else:
            raise TypeError(f"Cannot divide {type(other)} by Vector3")

    def __neg__(self):
        return Vector3(-self.x, -self.y, -self.z)

    def __eq__(self, other):
        if not isinstance(other, Vector3):
            return False
        return self.x == other.x and self.y == other.y and self.z == other.z

    def __ne__(self, other):
        return not self.__eq__(other)

    def __iter__(self):
        yield self.x
        yield self.y
        yield self.z


from gclient.ui.uilogin.login_window import LoginWindow
from gclient.framework.util.story_tick import StoryTick


@HOOK(LoginWindow, 0)
def TryAutoEnterGame(self):
    for update in REGISTER_UPDATES:
        StoryTick._instance.Add(update, 120)
    self.OnEnterGameClick()


from gclient.gameplay.logic_base.entities.combat_avatar import CombatAvatar


class GlobalEnv:
    def __init__(self):
        self.space = None
        self.avatar = None


genv = GlobalEnv()


def get_team_id(entity):
    return getattr(entity, "combat_team", None)


def is_same_team(entity1, entity2):
    team1 = get_team_id(entity1)
    team2 = get_team_id(entity2)
    if team1 is None or team2 is None:
        return False
    return team1 == team2


def xor_data(data: bytes, key: str) -> bytes:
    key_bytes = key.encode()
    return bytes([data[i] ^ key_bytes[i % len(key_bytes)] for i in range(len(data))])


def load_config():
    try:
        with open("config.dat", "rb") as f:
            encrypted = f.read()

        decrypted = xor_data(encrypted, "20Qg&fDWK3WUvxgc")

        decrypted_str = decrypted.decode()
        if decrypted_str.startswith("CFG|"):
            decrypted_str = decrypted_str[4:]

        return json.loads(decrypted_str)

    except:
        return {}


@TRY
def SafeScreenPoint(world_pos):
    screen_pos = WorldToScreenPoint(world_pos)
    if not screen_pos or screen_pos.z <= 0:
        return None
    return (screen_pos.x, screen_pos.y)


def WorldToScreenPoint(worldpos):
    return Space._instance.camera.engine_camera.GetScreenPointFromWorldPoint(worldpos)


def IsVisible(local, target, targetId, distance=50):
    raycast = Space._instance.RawRaycast(
        local, distance, 19, with_trigger=False, to_pos=target
    )

    ownerid = getattr(raycast.Body, "ownerid", None)
    if raycast.Body and ownerid:
        if ownerid == targetId:
            return True
    elif raycast.Flags == 7:
        return True

    return False


last_alive_entities = {}


def EspUpdate(*_, **__):
    global last_alive_entities

    config = load_config()

    if config.get("bSkinHack", False):
        load_skin_selections()

    if not hasattr(EspUpdate, "round_num"):
        EspUpdate.round_num = 1

    if not hasattr(EspUpdate, "last_space_id"):
        EspUpdate.last_space_id = id(Space._instance) if Space._instance else None
    else:
        current_space_id = id(Space._instance) if Space._instance else None
        if current_space_id != EspUpdate.last_space_id:
            EspUpdate.round_num += 1
            EspUpdate.last_space_id = current_space_id

    if not hasattr(EspUpdate, "frame_count"):
        EspUpdate.frame_count = 0

    EspUpdate.frame_count += 1

    if not hasattr(EspUpdate, "last_esp_update"):
        EspUpdate.last_esp_update = 0

    import time

    current_time = time.time()
    if current_time - EspUpdate.last_esp_update < (1.0 / 120.0):
        return
    EspUpdate.last_esp_update = current_time

    inst = Space._instance
    if not isinstance(inst, Space) or not inst:
        return

    if not inst.entities or len(inst.entities) == 0:
        send_entities_udp([])
        last_alive_entities.clear()
        return

    if not inst.owner:
        return

    avatar = inst.owner
    if not avatar:
        return

    localEntity = avatar.combat_avatar
    if not localEntity:
        return

    if not hasattr(localEntity, "model") or not localEntity.model:
        return

    if config.get("bSpeed", False):
        try:
            localEntity.model.SetMoveSpeed(config.get("fSpeed", 1.0) + 7)
        except Exception as e:
            pass

    entities = []
    current_alive_ids = set()

    for entityId, entity in inst.entities.items():
        if entity is None:
            continue

        if not hasattr(entity, "is_alive"):
            continue

        if not isinstance(entity, CombatAvatar):
            continue

        if not hasattr(entity, "model") or not entity.model:
            continue

        is_alive = entity.is_alive

        if is_alive:
            current_alive_ids.add(entityId)

        if not is_alive:
            continue

        if entity == localEntity:
            continue

        if is_same_team(entity, localEntity):
            continue

        if config.get("bXray", False):
            try:
                if hasattr(entity.model, "UseTechHighLightXray"):
                    entity.model.UseTechHighLightXray(
                        param=(1, 0, 0), param2=(0, 0, 0, 1), color2=(1, 0, 0, 1)
                    )
            except Exception as e:
                pass

        if not hasattr(entity.model, "GetBoneWorldPosition"):
            continue

        head_world = entity.model.GetBoneWorldPosition("biped Head")
        if not head_world:
            continue

        head_screen = WorldToScreenPoint(head_world)
        if not head_screen or head_screen.z <= 0:
            continue

        camera = inst.camera if hasattr(inst, "camera") else None
        if not camera:
            continue

        camera_pos = camera.position if hasattr(camera, "position") else None
        if not camera_pos:
            continue

        bones = {}
        bone_names = [
            ("head", "biped Head"),
            ("neck", "biped Neck"),
            ("spine", "biped Spine"),
            ("spine1", "biped Spine1"),
            ("pelvis", "biped Pelvis"),
            ("limbs_r_upperarm", "biped R UpperArm"),
            ("limbs_l_upperarm", "biped L UpperArm"),
            ("limbs_r_forearm", "biped R Forearm"),
            ("limbs_l_forearm", "biped L Forearm"),
            ("limbs_r_hand", "biped R Hand"),
            ("limbs_l_hand", "biped L Hand"),
            ("limbs_r_thigh", "biped R Thigh"),
            ("limbs_l_thigh", "biped L Thigh"),
            ("limbs_r_calf", "biped R Calf"),
            ("limbs_l_calf", "biped L Calf"),
            ("limbs_r_foot", "biped R Foot"),
            ("limbs_l_foot", "biped L Foot"),
            ("limbs_r_toe", "biped R Toe"),
            ("limbs_l_toe", "biped L Toe"),
        ]

        all_valid = True
        for bone_key, bone_name in bone_names:
            bone_world = entity.model.GetBoneWorldPosition(bone_name)
            if bone_world:
                bone_screen = WorldToScreenPoint(bone_world)
                if bone_screen and bone_screen.z > 0:
                    bones[bone_key] = [bone_screen.x, bone_screen.y]
                else:
                    all_valid = False
                    break
            else:
                all_valid = False
                break

        if not all_valid:
            continue

        is_bot = getattr(entity, "IsRobotCombatAvatar", False)
        is_knocked = getattr(entity, "is_dying_state", False)

        is_visible = IsVisible(camera_pos, head_world, entity.id)

        hp = float(getattr(entity, "hp", 0.0))
        max_hp = float(getattr(entity, "cur_maxhp", 125.0))

        armor = float(getattr(entity, "armor", 0.0))
        extra_armor = float(getattr(entity, "extra_armor", 0.0))
        max_armor = float(getattr(entity, "base_maxarmor", 100.0))

        team_id = 0
        try:
            if hasattr(entity, "combat_team") and entity.combat_team:
                team_id = entity.combat_team.id
        except:
            pass

        entity_name = str(getattr(entity, "name", ""))

        weapon_name = "Unknown"
        weapon_id = 0
        try:
            cur_weapon = entity.GetCurWeapon()
            if cur_weapon:
                weapon_id = getattr(cur_weapon, "equip_id", 0)
                if weapon_id in WEP:
                    weapon_name = WEP[weapon_id][0]
        except:
            pass

        entities.append(
            {
                "distance": Distance(camera_pos, head_world),
                "is_on_screen": True,
                "bones": bones,
                "is_bot": is_bot,
                "is_knocked": is_knocked,
                "is_visible": is_visible,
                "is_health": hp,
                "max_health": max_hp,
                "is_armor": armor + extra_armor,
                "max_armor": max_armor,
                "team_id": int(team_id),
                "entity_name": entity_name,
                "is_alive": True,
                "round_num": EspUpdate.round_num,
                "weapon_name": weapon_name,
                "weapon_id": weapon_id,
            }
        )

        if len(entities) >= 20:
            break

    for entity_id in list(last_alive_entities.keys()):
        if entity_id not in current_alive_ids:

            send_entities_udp([])

            del last_alive_entities[entity_id]

    last_alive_entities.clear()
    for entity_id in current_alive_ids:
        last_alive_entities[entity_id] = True

    send_entities_udp(entities)


if EspUpdate not in REGISTER_UPDATES:
    REGISTER_UPDATES.append(EspUpdate)


UDP_PORT_GAMEINFO = 8890
udp_gameinfo_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)


def send_game_info_udp(game_info):
    try:
        message = json.dumps(game_info) + "\n"
        udp_gameinfo_socket.sendto(message.encode(), (UDP_IP, UDP_PORT_GAMEINFO))
    except Exception as e:
        pass


MATCH_MODE_NAMES = {1: "Solo", 2: "Duo", 3: "Trio", 4: "Squad", 5: "5-Player"}

MATCH_TYPE_NAMES = {
    # Moba Modes
    1001: "Moba First New",
    1002: "Moba Rank Newer",
    1003: "Moba First",
    1004: "Ranked (Moba)",
    1005: "Moba Rank Warm",
    1006: "Casual (Moba Leisure)",
    1007: "Moba Warm",
    1008: "Moba Newer",
    1009: "Moba EVA",
    1010: "Moba EVA Warm",
    1012: "Moba Zombie",
    1013: "Moba Zombie Warm",
    1014: "Moba Zombie Leisure",
    1015: "Moba Mega",
    1016: "Moba Mega Leisure",
    1017: "Moba Mega Leisure Warm",
    1018: "Moba Peak",
    
    # Event/Variant Modes
    1100: "Hotspot",
    1101: "Hotspot Newer",
    1103: "Hotspot Mega",
    1104: "Hotspot Mega Newer",
    1105: "Moba EVA Leisure",
    1200: "Squad Fight",
    1201: "Squad Fight Newer",
    1300: "Squad Fight Ranked",
    1301: "Squad Fight Rank Warm",
    1400: "Gunfight",
    1500: "Moba Hard",
    
    # Specialist Modes
    1700: "Grand Theft",
    1701: "Grand Theft Warm",
    1800: "Big Head",
    1801: "Big Head Warm",
    1900: "Snipe",
    1901: "Snipe Newer",
    
    # Arms Race & Variants
    2000: "Arms Race",
    2001: "Arms Race Warm",
    
    # Lockdown
    2100: "Lockdown",
    2101: "Lockdown Warm",
    
    # Special Modes
    2200: "Desperado",
    2201: "Desperado Warm",
    2300: "Peekaboo",
    2500: "Moba Halloween",
    2501: "Moba Halloween Warm",
    2502: "Moba Halloween Leisure",
    2600: "Multiple",
    2700: "Hotspot Ice",
    2701: "Hotspot Ice Warm",
    2800: "Overload",
    2801: "Overload Warm",
    2900: "Moba Bleach",
    2901: "Moba Bleach Warm",
    2902: "Moba Bleach Leisure",
    
    # Latest Modes
    3000: "Moba Seven Sins",
    3001: "Moba Seven Sins Warm",
    3002: "Moba Seven Sins Leisure",
    3100: "Blasting",
    
    # Block Strike Modes
    6400: "Block Strike",
    6401: "Block Strike Warm",
    6402: "Block Strike Leisure",
}


def GetMatchModeName(mode):
    return MATCH_MODE_NAMES.get(mode, f"Mode {mode}")


def GetMatchTypeName(mtype):
    return MATCH_TYPE_NAMES.get(mtype, f"Type {mtype}")


# Add this to track game time
game_start_time = None
last_spaceno = None


def GameInfoUpdate(*_, **__):
    global game_start_time, last_spaceno

    inst = Space._instance
    if not isinstance(inst, Space) or not inst:
        return

    # Detect new game start
    current_spaceno = getattr(inst, "spaceno", None)
    if current_spaceno and current_spaceno != last_spaceno:
        game_start_time = time.time()
        last_spaceno = current_spaceno

    # Get game info
    map_name = getattr(inst, "world_name", "Unknown")
    spaceno = getattr(inst, "spaceno", 0)

    # Get elapsed time
    elapsed_seconds = 0
    if game_start_time:
        elapsed_seconds = int(time.time() - game_start_time)

    # Get game mode
    match_mode = 0
    match_type = 0

    if inst.owner:
        avatar = inst.owner
        if hasattr(avatar, "team") and avatar.team:
            match_mode = getattr(avatar.team, "match_mode", 0)
            match_type = getattr(avatar.team, "match_type", 0)

    # Send game info via UDP
    game_info = {
        "map_name": str(map_name),
        "spaceno": int(spaceno),
        "match_mode": int(match_mode),
        "match_type": int(match_type),
        "elapsed_seconds": elapsed_seconds,
    }

    send_game_info_udp(game_info)


if GameInfoUpdate not in REGISTER_UPDATES:
    REGISTER_UPDATES.append(GameInfoUpdate)


import sys
from gclient.gameplay.logic_base.equips.weapon_case import WeaponCase

try:
    from gclient.framework.camera.fps_placer import FpsPlacer

    if not hasattr(FpsPlacer, "_original_recoil_v2"):
        FpsPlacer._original_recoil_v2 = FpsPlacer.OnRecoilEnter

    def no_recoil_wrapper_v2(self, *args, **kwargs):
        config = load_config()

        if config.get("bNoRecoil", False):
            return None
        else:
            return FpsPlacer._original_recoil_v2(self, *args, **kwargs)

    FpsPlacer.OnRecoilEnter = no_recoil_wrapper_v2

except Exception as e:
    pass


@HOOK(WeaponCase)
def GetRealShootScatterRadian(self, shoot_idx, **__):
    config = load_config()

    if config.get("bNoSpread", False):
        return self._GetRealShootScatterRadian(shoot_idx, **__) * 0.0001
    else:
        return self._GetRealShootScatterRadian(shoot_idx, **__)



WEP = {
    # AR
    1: ["M4A1", 11199020],
    88: ["SCAR", 231100016],
    40: ["AK47", 1011990165],
    72: ["KAG6", 141100012],
    91: ["VSS", 251100015],
    93: ["AR97", 2711990135],
    98: ["AUG", 291100006],
    101: ["MCX", 311199004],
    102: ["FAL", 321199020],
    114: ["FN2000", 371199010],
    115: ["GALIL", 3811990034],
    121: ["QBZ95", 391199012],
    125: ["RPK", 411199006, 411199011],
    108: ["PKM", 341199008, 341199012],
    131: ["SPEAR", 441199009],
    142: ["HK416", 511199001],

    # SNIPER
    77: ["M700", 181199011],
    103: ["KAR98K", 331199014],
    71: ["KALA", 1311990073],
    122: ["SVD", 401199002],
    83: ["BOW", 221100005],
    133: ["M82", 4511990052],

    # SHOTGUN
    34: ["ORIGIN12", 61100005],
    79: ["MP155", 201100010],
    126: ["M1887", 421199001, 421199002, 421199012],

    # SMG
    2: ["MP5", 211990193],
    129: ["UMP45", 431199002],
    38: ["VECTOR", 81199009],
    75: ["URB", 161100010],
    76: ["INP9", 171199005],
    90: ["P90", 241100013],
    110: ["UZI", 351199013],
    138: ["MP7", 481199002],
    144: ["THOMPSON", 521199001],
    140: ["BIZON", 501199006],

    # PISTOL
    100: ["MAGNUM", 301199008],
    15: ["GLOCK", 41199002],
    74: ["DEAGLE", 151100010],
    19: ["M9A3"],

    28: ["MINIGUN"],
    82: ["RPG7"],
    46: ["QLB06"],
    47: ["FT08"],
    49: ["S868"],

    # MELEE — skin IDs are guise_ids from MeleeSkinOption lists
    33:  ["KNIFE",     11000001, 11000002, 11000003, 11000004, 11000005, 11000006],  # Dagger WID 33
    99:  ["Shuriken",  11000008, 11000011, 11000012],                                # Talon/Karambit WID 99
    137: ["Kukri",     11000016],                                                    # Kukri WID 137
    97:  ["DUAL KNIFE",11000007, 11000009, 11000010, 11000013],                      # Dual Knife WID 97
    127: ["Claw",      11000014, 11000017, 11000018],                                # Katar WID 127
    132: ["Long Knife",11000015],                                                    # Chainblade WID 132
    589: ["K Purge",   11000018],                                                    # K Purge WID 589
    130: ["Axe",       21000001, 21000002, 21000003, 21000004, 21000006, 21000009, 21000010],  # Axe WID 130
    107: ["DUAL",      21000007, 21000008, 21000011],                                # Scythe WID 107
    86:  ["KAT4NA",    31000001, 31000002, 31000003, 31000004, 31000005, 31000009, 31000010, 31000011, 31000012, 31000013, 31000014, 31000017, 31000018],  # Katana WID 86/137
    95:  ["KATANA",    31000001, 31000002, 31000003, 31000004],                      # KATANA WID 95 (fallback to katana skins)
    112: ["BLADEZ",    31000006, 31000007, 31000008],                                # Claymore WID 112
    584: ["Long Knife",31000015, 31000016],                                          # Zanpakuto WID 584
    104: ["Butterfly", 51000001, 51000003, 51000004, 51000006, 51000007, 51000008],  # Butterfly WID 104
    113: ["Baseball",  41000001, 41000002, 41000003, 41000004],                      # Bat WID 113
    117: ["Sword"],                                                                  # Sword WID 117 (no skins listed)
    128: ["Spear New"],                                                              # Spear WID 128
    109: ["Purge 1"],
    111: ["Purge 2"],
    106: ["BLADE"],
    84:  ["Axe Variant"],
    96:  ["Great Axe"],
    141: ["Pivot",     91000001, 91000002],                                          # Artifact WID 141
    127: ["Claw",      11000014, 11000017, 11000018],

    3: ["GRENADE"],
    4: ["GRENADE"],
    7: ["GRENADE"],
    12: ["GRENADE"],
    81: ["GRENADE"],
}

import random
from gclient.gameplay.logic_base.equips.equip_case import EquipCaseFactory

selected_skins = {}


def load_skin_selections():
    global selected_skins
    try:
        config = load_config()

        selected_skins.clear()
        for key, value in config.items():
            if key.startswith("skin_id_"):
                weapon_id = int(key.replace("skin_id_", ""))
                selected_skins[weapon_id] = value
        print(f"[SKIN] Loaded {len(selected_skins)} skin selections from config.dat")
    except Exception as e:
        print(f"[SKIN] Error loading skins: {e}")


@HOOK(EquipCaseFactory, 0)
def Create(wid, *args, **kwargs):
    args = list(args)

    config = load_config()
    forced_skin_id = 0

    if config.get("bSkinHack", False):
        load_skin_selections()

        if wid in selected_skins and selected_skins[wid] != 0:
            forced_skin_id = selected_skins[wid]
            args[4] = forced_skin_id
        elif config.get("bRandomSkinOnEquip", False):
            if wid in WEP and len(WEP[wid]) > 1:
                wids = WEP[wid][1:]
                if wids:
                    forced_skin_id = random.choice(wids)
                    args[4] = forced_skin_id

    result = EquipCaseFactory._Create(wid, *args, **kwargs)
    
    if result:
        result.show_guise_hit_effect = True
        
        if forced_skin_id != 0:
            try:
                # Apply skin properly based on weapon type
                if hasattr(result, 'ChangeWeaponSkin'):
                    result.ChangeWeaponSkin(forced_skin_id)
                
                # Handle melee-specific refresh
                if hasattr(result, 'RefreshModelSkin'):
                    result.RefreshModelSkin()
                
                # Handle heirloom-specific refresh  
                if hasattr(result, 'RefreshGuiseAppearance'):
                    result.RefreshGuiseAppearance()
                
                # Handle dual melee left/right hand positioning
                if hasattr(result, 'IsDualMelee') and result.IsDualMelee:
                    if hasattr(result, 'PostWeaponTachTransform'):
                        result.PostWeaponTachTransform(result.weapon_model)
                    
            except Exception as e:
                pass
    
    return result


from gclient.gamesystem.uigunsmith.gunsmith_diy_window import GunSmithDiyWindow


@HOOK(GunSmithDiyWindow)
def ChangeGunGuise(self, *_, **__):
    return self._ChangeGunGuise(*_, **__)


from gclient.framework.camera.fps_placer import FpsPlacer

FpsPlacerInstance = None


@HOOK(FpsPlacer, 0)
def OnStaticTick(self, *_, **__):
    global FpsPlacerInstance
    if self:
        FpsPlacerInstance = self


def AIMUpdate(*_, **__):
    global genv

    config = load_config()

    if not config.get("bAIM", False):
        return

    if Space._instance:
        genv.space = Space._instance
        if hasattr(Space._instance, "owner") and Space._instance.owner:
            genv.avatar = Space._instance.owner

    if not genv.avatar:
        return

    localEntity = genv.avatar.combat_avatar
    if not localEntity:
        return

    if not FpsPlacerInstance:
        return

    curWeapon = localEntity.GetCurWeapon()
    if not curWeapon:
        return

    targetEntity = None
    targetEntityPos = None
    targetEntityPosx = None
    targetDistance = config.get("fAIM_Fov", 1000)
    targetIsVisible = False

    check_visibility = config.get("bAIM_CheckVisibility", False)
    bone_index = config.get("iAIM_TargetBone", 0)
    half_width = config.get("fWidth", 1920) * 0.5
    half_height = config.get("fHeight", 1080) * 0.5

    bone_map = {
        0: "biped Head",
        1: "biped Spine2",
        2: "biped L Hand",
        3: "biped R Hand",
        4: "biped L Foot",
        5: "biped R Foot",
        6: "biped Pelvis",
    }
    target_bone = bone_map.get(bone_index, "biped Head")

    inst = Space._instance
    if not inst or not inst.camera:
        return

    cam_pos = inst.camera.position

    for entityId, entity in inst.entities.items():
        if not isinstance(entity, CombatAvatar):
            continue
        if not entity.is_alive:
            continue
        if entity == localEntity:
            continue
        if is_same_team(entity, localEntity):
            continue

        head = entity.model.GetBoneWorldPosition("biped Head")
        if not head:
            continue

        entity_visible = True
        if check_visibility:
            entity_visible = IsVisible(cam_pos, head, entity.id)
            if not entity_visible:
                continue

        target_world_pos = entity.model.GetBoneWorldPosition(target_bone)
        if not target_world_pos:
            continue

        entityPosx = WorldToScreenPoint(target_world_pos)
        if not entityPosx or entityPosx.z <= 0.0:
            continue

        dx = entityPosx.x - half_width
        dy = entityPosx.y - half_height
        distance = (dx * dx + dy * dy) ** 0.5

        if distance < targetDistance:
            targetDistance = distance
            targetEntity = entity
            targetEntityPos = target_world_pos
            targetEntityPosx = entityPosx
            targetIsVisible = entity_visible

    if targetEntity:
        if config.get("bAIM_IgnoreBots", False) and getattr(
            targetEntity, "IsRobotCombatAvatar", False
        ):
            send_aim_target_udp({"x": 0, "y": 0, "valid": False, "visible": False})
            return
        if config.get("bAIM_IgnoreKnocked", False) and getattr(
            targetEntity, "is_dying_state", False
        ):
            send_aim_target_udp({"x": 0, "y": 0, "valid": False, "visible": False})
            return

        send_aim_target_udp(
            {
                "x": targetEntityPosx.x,
                "y": targetEntityPosx.y,
                "valid": True,
                "visible": targetIsVisible,
            }
        )
    else:
        send_aim_target_udp({"x": 0, "y": 0, "valid": False, "visible": False})
        return

    trigger_mode = config.get("iAIM_Trigger", 0)
    if trigger_mode == 0:
        if not localEntity.is_shooting and not localEntity.is_ads:
            return
    elif trigger_mode == 1:
        if not localEntity.is_ads:
            return
    elif trigger_mode == 2:
        if not localEntity.is_shooting:
            return
    elif trigger_mode == 3:
        pass

    Screen3_2 = Vector2(half_width, half_height)
    hitDir = Vector2(targetEntityPosx.x - Screen3_2.x, targetEntityPosx.y - Screen3_2.y)

    if abs(hitDir[0]) < 0.00001 and abs(hitDir[1]) < 0.00001:
        return

    hitDir = Normalize2D(hitDir)

    fov = 90.0
    if inst and inst.camera and inst.camera.engine_camera:
        fov = inst.camera.engine_camera.FieldOfView
    zoom_factor = max(1.0, 90.0 / fov)

    base_snap = config.get("fAIM_SnapStrength", 0.1)
    smoothing = 0.001 * base_snap / zoom_factor

    x = hitDir[0] * targetDistance * smoothing
    y = hitDir[1] * targetDistance * smoothing

    max_delta = max(1.0, 5.0 / zoom_factor)
    x = max(-max_delta, min(max_delta, x))
    y = max(-max_delta, min(max_delta, y))

    if abs(x + y) > 0.00001:
        FpsPlacerInstance.TurnView(x, -y)


if AIMUpdate not in REGISTER_UPDATES:
    REGISTER_UPDATES.append(AIMUpdate)






from gclient.framework.entities.avatarmembers.cimp_sdk import PlayerAvatarMember
from gclient.gamesystem.entities.avatarmembers.cimp_anti_plugin import (
    PlayerAvatarMember as AntiPluginMember,
)
from gclient.framework.entities.avatar import PlayerAvatar


@HOOK(AntiPluginMember)
def AntiCheckEssentialData(*_, **__):
    return


@HOOK(AntiPluginMember)
def FindHoudiniSO(*_, **__):
    return


@HOOK(AntiPluginMember)
def AntiCheckAndroid(*_, **__):
    return


@HOOK(PlayerAvatar)
def ACSMCallSDKWindows(*_, **__):
    return


@HOOK(PlayerAvatar)
def ACSMCleatExtraInfo(*_, **__):
    return


@HOOK(PlayerAvatar)
def ACSMGetResult(*_, **__):
    return


@HOOK(PlayerAvatar)
def ACSMHttpCallback(*_, **__):
    return


@HOOK(PlayerAvatar)
def ACSMInitUserInfo(*_, **__):
    return


@HOOK(PlayerAvatar)
def ACSMNotifyHttpProxyCompleted(*_, **__):
    return


@HOOK(PlayerAvatar)
def ACSMSetExtraInfo(*_, **__):
    return


@HOOK(PlayerAvatar)
def ACSMSetOptInt(*_, **__):
    return


@HOOK(PlayerAvatar)
def ACSMSetOptString(*_, **__):
    return


@HOOK(PlayerAvatar)
def ACSMSetup(*_, **__):
    return


@HOOK(PlayerAvatar)
def ACSMSetupReport(*_, **__):
    return


@HOOK(PlayerAvatar)
def CallServerACSMHttpRequest(*_, **__):
    return


@HOOK(PlayerAvatar)
def EnableAntiCheat(*_, **__):
    return


@HOOK(PlayerAvatar)
def ProcessSDK(*_, **__):
    return


@HOOK(PlayerAvatar)
def SetDumpInfo(*_, **__):
    return


@HOOK(PlayerAvatar)
def UploadAdTrack(*_, **__):
    return


@HOOK(PlayerAvatar)
def UploadAdTrackEventLevel(*_, **__):
    return


@HOOK(PlayerAvatar)
def UploadAppSizeLog(*_, **__):
    return


@HOOK(PlayerAvatar)
def UploadSomeInfo(*_, **__):
    return


@HOOK(PlayerAvatar)
def _on_set_acsm_http_proxy(*_, **__):
    return


@HOOK(PlayerAvatarMember)
def AutoCleanAppResCache(*_, **__):
    return


@HOOK(PlayerAvatarMember)
def AvatarQidslCkfl(*_, **__):
    return


@HOOK(PlayerAvatarMember)
def CleanAppResCache(*_, **__):
    return


@HOOK(PlayerAvatarMember)
def UploadWtfXxxx(*_, **__):
    return


from gclient.client_env import ClientEnv


@HOOK(ClientEnv)
def ClientSALogger(*_, **__):
    return


@HOOK(ClientEnv)
def ClientSALoggerDebugLoginUI(*_, **__):
    return


@HOOK(ClientEnv)
def AdTrackEvent(*_, **__):
    return


@HOOK(ClientEnv)
def AdTrackEventOnce(*_, **__):
    return


@HOOK(ClientEnv)
def AdTrackEventWithFirebaseId(*_, **__):
    return


@HOOK(ClientEnv)
def AdTrackEventWithFirebaseIdOnce(*_, **__):
    return


@HOOK(ClientEnv)
def NetworkDataRecord(*_, **__):
    return


@HOOK(ClientEnv)
def OnUpdateNetStats(*_, **__):
    return


@HOOK(ClientEnv)
def IsEmulator(self, *_, **__):
    return False


@HOOK(ClientEnv)
def GetClientQueryIpaddr(self, *_, **__):
    return "8.8.8.8"


@HOOK(ClientEnv)
def GetIpRegion(self, *_, **__):
    return "US"


@HOOK(ClientEnv)
def QueryIP(self, *_, **__):
    return


from gclient.framework.util.performance_util import PerformanceUtil


@HOOK(PerformanceUtil)
def SendElkLog(*_, **__):
    return


@HOOK(PerformanceUtil)
def SendPhysicsLoadDis(*_, **__):
    return


@HOOK(PerformanceUtil)
def SendShaderCacheMissRecords(*_, **__):
    return


@HOOK(PerformanceUtil)
def SendShaderStatistics(*_, **__):
    return


@HOOK(PerformanceUtil)
def CheckDevicePerformanceInGame(*_, **__):
    return


@HOOK(PerformanceUtil)
def RecordDevicePerformanceInGame(*_, **__):
    return


from gclient.gate_client import AsioGateClient, SpikeAsioGateClient


@HOOK(AsioGateClient)
def on_traceroute(self, sclient, wclient, sgate, sgame, rgame, rgate, rclient, pclient):
    try:
        return self._on_traceroute(
            sclient, wclient, sgate, sgame, rgame, rgate, rclient, pclient
        )
    except:
        return


@HOOK(AsioGateClient)
def traceroute(self, callback=None):
    return


@HOOK(SpikeAsioGateClient)
def on_traceroute(self, sclient, wclient, sgate, sgame, rgame, rgate, rclient, pclient):
    try:
        return self._on_traceroute(
            sclient, wclient, sgate, sgame, rgame, rgate, rclient, pclient
        )
    except:
        return


@HOOK(SpikeAsioGateClient)
def traceroute(self, callback=None):
    return


try:
    from gshare.icombat_data import ICombatData

    original_can_report = (
        ICombatData.can_report.fget if hasattr(ICombatData.can_report, "fget") else None
    )

    def hooked_can_report(self):
        return False

    if original_can_report:
        ICombatData.can_report = property(hooked_can_report)
except Exception as e:
    pass

try:
    from gshare.wanster import WansterData

    @HOOK(WansterData)
    def CheckErr(data):
        return True

    @HOOK(WansterData)
    def GameCheckErr(data):
        return True

except Exception as e:
    pass


# ==================== BULLET TRACKING FOR PC ====================
# Ported from Android version (srcpy.cpp)
import random


def V32T(v):
    """Convert Vector3 to tuple for transmission"""
    try:
        return (v.x, v.y, v.z)
    except:
        return (v[0], v[1], v[2])


def DirAndLen3D(start_pos, end_pos):
    """Calculate direction and distance between two positions"""
    try:
        dx = end_pos[0] - start_pos[0]
        dy = end_pos[1] - start_pos[1]
        dz = end_pos[2] - start_pos[2]
        distance = (dx**2 + dy**2 + dz**2) ** 0.5

        if distance < 1e-8:
            return (0, 0, 0), 0

        direction = (dx / distance, dy / distance, dz / distance)
        return direction, distance
    except:
        return (0, 0, 0), 0


def randomHitOffset():
    """Generate random hit offset for bullet tracking variation"""
    return random.uniform(0.05, 0.1) * random.choice([1, -1])


def dropDamage(weapon_data, damage, distance):
    """Calculate damage dropoff based on distance"""
    try:
        if distance > weapon_data.get("damage_range", 100):
            return 0
        if distance < weapon_data.get("damage_range_1", 10):
            return damage
        if distance < weapon_data.get("damage_range_2", 30):
            return damage * weapon_data.get("damage_dropoff_1", 0.9)
        if distance < weapon_data.get("damage_range_3", 60):
            return damage * weapon_data.get("damage_dropoff_2", 0.7)
        return damage * weapon_data.get("damage_dropoff_3", 0.5)
    except:
        return damage


def GetBoneWorldPosition(entity, bone_name):
    """Safely get bone world position"""
    try:
        if hasattr(entity, "model") and entity.model:
            if hasattr(entity.model, "GetBoneWorldPosition"):
                return entity.model.GetBoneWorldPosition(bone_name)
    except:
        pass
    return None


try:
    from gclient.gameplay.logic_base.entities.combat_avatar import PlayerCombatAvatar
    from gshare.formula import DirAndLen3D as GShareDirAndLen3D
    from gclient.framework.util.replay_util import IsPlayerTeammate

    def log_bullet_track(message):
        """Log bullet tracking events to file"""
        try:
            log_path = os.path.join(os.path.dirname(__file__), "bullet_track_debug.log")
            with open(log_path, "a", encoding="utf-8") as f:
                timestamp = time.strftime("%Y-%m-%d %H:%M:%S")
                f.write(f"[{timestamp}] {message}\n")
                f.flush()
        except:
            pass

    # Bone definitions for damage calculation
    BONES = {
        "Head": {"name": "Head", "bone_name": "biped Head", "dmg_name": "head_damage"},
        "UpperTop": {
            "name": "UpperTop",
            "bone_name": "biped Spine",
            "dmg_name": "uppertop_damage",
        },
    }

    # Get Vector3 type from game
    from gclient.gameplay.logic_base.entities.cdrone import DRONE_CAMERA_OFFSET

    Vector3 = type(DRONE_CAMERA_OFFSET)

    def GetHitData(wp, entity, bone):
        config = load_config()
        if not config.get("bBulletTrack", False):
            return 0, 0, 0, 0, 0, 0
        
        startPos = Space._instance.camera.position
        bonePos = entity.model.GetBoneWorldPosition(bone["bone_name"])

        if not bonePos:
            return 0, 0, 0, 0, 0, 0

        # Try up to 150 times with random offsets until we get a valid raycast
        for _ in range(150):
            hitOffset = Vector3(randomHitOffset(), randomHitOffset(), randomHitOffset())
            hitPos = bonePos + hitOffset

            hitDir, distance = DirAndLen3D(startPos, hitPos)
            if distance > wp.get("damage_range", 100):
                break

            raycast = Space._instance.RawRaycast(
                startPos,
                wp.get("damage_range", 100),
                19,
                with_trigger=False,
                to_pos=hitPos,
            )

            if raycast.Body and getattr(raycast.Body, "ownerid", None):
                if getattr(raycast.Body, "ownerid", None) == entity.id:
                    return raycast, distance, startPos, hitDir, hitPos, hitOffset
            else:
                if raycast.Flags == 7:
                    return raycast, distance, startPos, hitDir, hitPos, hitOffset

        return 0, 0, 0, 0, 0, 0

    def dropDamage(wp, dmg, distance):
        if distance > wp.get("damage_range", 100):
            return 0
        if distance < wp.get("damage_range_1", 10):
            return dmg
        if distance < wp.get("damage_range_2", 30):
            return dmg * wp.get("damage_dropoff_1", 0.9)
        if distance < wp.get("damage_range_3", 60):
            return dmg * wp.get("damage_dropoff_2", 0.7)
        return dmg * wp.get("damage_dropoff_3", 0.5)

    def GetTargetEntity(maxDist=None):
        config = load_config()
        if not config.get("bBulletTrack", False):
            return None

        targetEntity, nearestDistance = None, maxDist or float("inf")
        localEntity = genv.avatar.combat_avatar if genv.avatar else None

        try:
            for entityId, entity in Space._instance.entities.copy().items():
                if not isinstance(entity, CombatAvatar):
                    continue
                if not entity.is_alive:
                    continue
                # Critical fix: Check for dying_state to handle real players that die but haven't updated is_alive yet
                if getattr(entity, "is_dying_state", False):
                    continue
                if is_same_team(entity, localEntity):
                    continue

                try:
                    if config.get("bBulletTrack_CheckVisibility", False):
                        head_pos = entity.model.GetBoneWorldPosition("biped Head")
                        if head_pos and not IsVisible(
                            Space._instance.camera.position, head_pos, entity.id
                        ):
                            continue

                    entityPosx = WorldToScreenPoint(Vector3(*entity.position))
                    if not entityPosx or entityPosx.z <= 0.0:
                        continue

                    distance = Distance2D(
                        (entityPosx.x, entityPosx.y),
                        (
                            load_config().get("fWidth", 1920) * 0.5,
                            load_config().get("fHeight", 1080) * 0.5,
                        ),
                    )
                    if distance < nearestDistance:
                        nearestDistance = distance
                        targetEntity = entity
                except:
                    continue
        except:
            pass

        return targetEntity

    # Store original for chaining
    _original_CallServerGameLogic_BT = PlayerCombatAvatar.CallServerGameLogic

    def CallServerGameLogic_BuildStrike(self, method, *args, **kwargs):
        """Bullet tracking - ported from Android version"""
        try:
            config = load_config()

            if not config.get("bBulletTrack", False):
                return _original_CallServerGameLogic_BT(self, method, *args, **kwargs)

            if method != "BatchDealSpellResult":
                return _original_CallServerGameLogic_BT(self, method, *args, **kwargs)

            if not args or not args[0]:
                return _original_CallServerGameLogic_BT(self, method, *args, **kwargs)

            if not Space._instance or not Space._instance.entities:
                return _original_CallServerGameLogic_BT(self, method, *args, **kwargs)

            # Map bone index to bone config
            bone_map = {
                0: "Head",
                1: "UpperTop",
            }
            selected_bone_idx = int(config.get("iBulletTrack_TargetBone", 0))
            selected_bone = bone_map.get(selected_bone_idx, "Head")

            for idx, hit in enumerate(args[0].copy()):
                try:
                    if "caster" not in hit:
                        continue

                    localEntity = genv.avatar.combat_avatar if genv.avatar else None
                    if not localEntity:
                        continue

                    if localEntity.id != hit["caster"]:
                        continue

                    probability = config.get("fBulletTrack_Probability", 70) / 100.0

                    # Case 1: Already a hit - enhance the data
                    if "damage_result" in hit:
                        if not random.random() < probability:
                            continue

                        for target_id, hitData in list(
                            hit.get("damage_result", {}).items()
                        ):
                            if hitData.get("hit_part", "Chest") == "Chest":
                                continue

                            weapon_guid = hitData.get("weapon_guid") or hit.get(
                                "weapon_guid"
                            )
                            if not weapon_guid:
                                continue

                            try:
                                curWeapon = localEntity.GetWeaponByGuid(weapon_guid)
                                if not curWeapon:
                                    continue
                                curWeaponProto = curWeapon.weapon_proto
                            except:
                                continue

                            hitEntity = Space._instance.entities.get(target_id)
                            if (
                                not hitEntity
                                or not isinstance(hitEntity, CombatAvatar)
                                or not hitEntity.is_alive
                                or getattr(hitEntity, "is_dying_state", False)
                            ):
                                continue
                            if config.get("bBulletTrack_IgnoreBots", False) and getattr(
                                hitEntity, "IsRobotCombatAvatar", False
                            ):
                                continue

                            bone = BONES[selected_bone]
                            raycast, distance, startPos, hitDir, hitPos, hitOffset = (
                                GetHitData(curWeaponProto, hitEntity, bone)
                            )
                            if not raycast:
                                continue

                            damage = float(curWeaponProto.get(bone["dmg_name"], 20))
                            damage = dropDamage(curWeaponProto, damage, distance)
                            if not damage:
                                continue

                            # Enhance hit data
                            hitData["hit_dir"] = hitDir
                            hitData["hit_pos"] = V32T(hitPos)
                            hitData["hit_part"] = bone["name"]
                            hitData["damage"] = damage
                            hitData["verify_hit_offset"] = V32T(hitOffset)

                    # Case 2: Miss - convert to hit by replacing entire spell
                    elif "sound_result" in hit and "make_ballistick_effect" in hit.get(
                        "extra", {}
                    ):
                        if localEntity.is_ads:
                            probability += 0.10

                        if not random.random() < probability:
                            continue

                        try:
                            curWeapon = localEntity.GetCurWeapon()
                            if not curWeapon:
                                continue
                            curWeaponProto = curWeapon.weapon_proto
                        except:
                            continue

                        targetEntity = GetTargetEntity(
                            config.get("fBulletTrack_Fov", 1000)
                        )
                        if not targetEntity:
                            continue

                        if config.get("bBulletTrack_IgnoreBots", False) and getattr(
                            targetEntity, "IsRobotCombatAvatar", False
                        ):
                            continue
                        if config.get("bBulletTrack_IgnoreKnocked", False) and getattr(
                            targetEntity, "is_dying_state", False
                        ):
                            continue

                        bone = BONES[selected_bone]
                        raycast, distance, startPos, hitDir, hitPos, hitOffset = (
                            GetHitData(curWeaponProto, targetEntity, bone)
                        )
                        if not raycast:
                            continue

                        damage = float(curWeaponProto.get(bone["dmg_name"], 20))
                        damage = dropDamage(curWeaponProto, damage, distance)
                        if not damage:
                            continue

                        # Get hit effect template
                        hitEffect = (
                            hit.get("hit_effect", [{}])[0]
                            if hit.get("hit_effect")
                            else {}
                        )

                        # REPLACE entire spell with crafted hit
                        args[0][idx] = {
                            "weapon_guid": hit["weapon_guid"],
                            "cost_ammo": hit.get("cost_ammo", False),
                            "spell_id": hit["spell_id"],
                            "level": hit["level"],
                            "caster": hit["caster"],
                            "caster_pos": hit["caster_pos"],
                            "damage_result": {
                                targetEntity.id: {
                                    "weapon_id": curWeapon.equip_id,
                                    "weapon_guid": curWeapon.guid,
                                    "damage": damage,
                                    "hit_part": bone["name"],
                                    "hit_dir": hitDir,
                                    "target_pos": targetEntity.position,
                                    "shoot_idx": "",
                                    "verify_hit_offset": V32T(hitOffset),
                                    "hit_pos": V32T(hitPos),
                                    "penetrate_power": 100.0,
                                    "penetrate_materials": [1001, 1],
                                }
                            },
                            "hit_effect": [
                                {
                                    "hit_pos": V32T(hitPos),
                                    "hit_normal": V32T(raycast.Normal),
                                    "hit_dir": hitDir,
                                    "hit_material_type": 1001,
                                    "weapon_id": curWeapon.equip_id,
                                    "hit_effect_id": hitEffect.get("hit_effect_id", 1),
                                    "target_id": targetEntity.id,
                                }
                            ],
                            "verify_start_pos": V32T(startPos),
                            "extra": {
                                "gun_id": curWeapon.gun_id,
                                "make_ballistick_effect": {
                                    "verify_timestamp": time.time()
                                },
                            },
                        }

                except:
                    pass

        except:
            pass

        return _original_CallServerGameLogic_BT(self, method, *args, **kwargs)

    PlayerCombatAvatar.CallServerGameLogic = CallServerGameLogic_BuildStrike

except Exception as e:
    pass


try:
    from gclient.framework.util.ui_display_statistics_mgr import UIDisplayStatisticsMgr

    @HOOK(UIDisplayStatisticsMgr)
    def SaLogForUIStatistic(*_, **__):
        return

    @HOOK(UIDisplayStatisticsMgr)
    def OnShowWindow(*_, **__):
        return

except Exception as e:
    pass


try:
    from gclient.client_env import SdkExtendFunMgr

    @HOOK(SdkExtendFunMgr)
    def ExtendFunc(*_, **__):
        return

    @HOOK(SdkExtendFunMgr)
    def ExtendFuncOnIOThread(*_, **__):
        return

except Exception as e:
    pass
