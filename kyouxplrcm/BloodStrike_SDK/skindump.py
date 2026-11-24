# melee_skin_dumper.py

import json
import time
import os

cpp_lines = []
json_data = {
    "timestamp": time.strftime("%Y-%m-%d %H:%M:%S"),
    "melee_weapons": {},
    "skin_data": {},
    "equip_case_registry": {},
    "prototype_data": {},
    "weapon_case_data": {}
}

def cpp_append(line):
    """Append a line to the C++ output buffer"""
    cpp_lines.append(line)
    print(f"[MELEE DUMP] {line}")

def line_append(line):
    """Append a line and also add to C++ buffer"""
    cpp_lines.append(line)

def json_append(category, key, data):
    """Append data to JSON output"""
    if category not in json_data:
        json_data[category] = {}
    json_data[category][str(key)] = data

def dump_melee_skins():
    """Dump all melee skin data from the game"""
    
    cpp_append("========================================")
    cpp_append("MELEE SKIN DUMPER STARTED")
    cpp_append("========================================")
    
    # Method 1: Try to get data from melee_weapon_data module
    try:
        from gclient.data.melee_weapon_data import melee_weapon_data
        cpp_append("[OK] Imported melee_weapon_data")
        
        if hasattr(melee_weapon_data, 'items'):
            for item_id, item_data in melee_weapon_data.items():
                dump_item(item_id, item_data, "melee_weapons")
        elif isinstance(melee_weapon_data, dict):
            for item_id, item_data in melee_weapon_data.items():
                dump_item(item_id, item_data, "melee_weapons")
        else:
            cpp_append(f"[INFO] melee_weapon_data type: {type(melee_weapon_data)}")
            cpp_append(f"[INFO] dir: {[x for x in dir(melee_weapon_data) if not x.startswith('_')][:20]}")
    except Exception as e:
        cpp_append(f"[FAIL] Could not import melee_weapon_data: {e}")
    
    # Method 2: Try to get skin special attr data
    try:
        from gclient.data.melee_skin_special_attr_data import melee_skin_special_attr_data
        cpp_append("[OK] Imported melee_skin_special_attr_data")
        
        if hasattr(melee_skin_special_attr_data, 'items'):
            for skin_id, skin_data in melee_skin_special_attr_data.items():
                dump_item(skin_id, skin_data, "skin_special_attrs")
        elif isinstance(melee_skin_special_attr_data, dict):
            for skin_id, skin_data in melee_skin_special_attr_data.items():
                dump_item(skin_id, skin_data, "skin_special_attrs")
        else:
            cpp_append(f"[INFO] melee_skin_special_attr_data type: {type(melee_skin_special_attr_data)}")
    except Exception as e:
        cpp_append(f"[FAIL] Could not import melee_skin_special_attr_data: {e}")
    
    # Method 3: Get equip case registry
    try:
        from gclient.gameplay.logic_base.equips.equip_case import EquipCaseFactory
        cpp_append("[OK] Imported EquipCaseFactory")
        
        if hasattr(EquipCaseFactory, '_registry'):
            for weapon_id, case_class in EquipCaseFactory._registry.items():
                json_append("equip_case_registry", weapon_id, str(case_class))
                cpp_append(f"[REGISTRY] Weapon {weapon_id} -> {case_class.__name__}")
        
        # Try to access all registered classes
        if hasattr(EquipCaseFactory, '_cls_registry'):
            for name, cls in EquipCaseFactory._cls_registry.items():
                json_append("cls_registry", name, str(cls))
    except Exception as e:
        cpp_append(f"[FAIL] Could not import EquipCaseFactory: {e}")
    
    # Method 4: Try to get equip prototypes from the pool
    try:
        from gshare import equip_proto_pool
        cpp_append("[OK] Imported equip_proto_pool")
        
        melee_item_ids = [
            33,    # KNIFE
            86,    # KAT4NA
            95,    # KATANA
            106,   # BLADE
            84,    # Axe
            96,    # Great Axe
            97,    # DUAL KNIFE
            107,   # DUAL
            112,   # BLADEZ
            113,   # Baseball
            117,   # Sword
            137,   # Kukri
            99,    # Shuriken
            132,   # Long Knife
            128,   # Spear New
            109,   # Purge 1
            111,   # Purge 2
            589,   # K Purge
            127,   # Claw
            141,   # Pivot
            1,
            2,
            3,
            4,
            5,
        ]
        
        for weapon_id in melee_item_ids:
            try:
                if hasattr(equip_proto_pool, 'Get'):
                    proto = equip_proto_pool.Get(weapon_id)
                    if proto:
                        dump_proto(weapon_id, proto)
                        cpp_append(f"[PROTO] Got proto for weapon {weapon_id}")
                    else:
                        cpp_append(f"[PROTO] No proto for weapon {weapon_id}")
            except Exception as e:
                cpp_append(f"[PROTO] Error getting proto for {weapon_id}: {e}")
    except Exception as e:
        cpp_append(f"[FAIL] Could not import equip_proto_pool: {e}")
    
    # Method 5: Dump from Space instance if available
    try:
        from gclient.framework.entities.space import Space
        if Space._instance:
            cpp_append("[OK] Space instance found, scanning entities...")
            
            for entity_id, entity in Space._instance.entities.items():
                try:
                    if hasattr(entity, 'backpack') and entity.backpack:
                        for slot_name in dir(entity.backpack):
                            if slot_name.startswith('GetBy') and 'Weapon' in slot_name:
                                try:
                                    weapons = getattr(entity.backpack, slot_name)()
                                    for weapon in weapons:
                                        if hasattr(weapon, 'equip_type'):
                                            equip_type = weapon.equip_type
                                            if equip_type in [2, 3, 25]:  # MELEE, GUN_MELEE, HEIRLOOM
                                                dump_equip_item(weapon)
                                except:
                                    pass
                except:
                    pass
    except Exception as e:
        cpp_append(f"[FAIL] Space scan error: {e}")
    
    # Save all data
    save_dump()
    
    cpp_append("========================================")
    cpp_append("MELEE SKIN DUMPER COMPLETE")
    cpp_append("========================================")


def dump_item(item_id, item_data, category):
    """Dump an individual item's data"""
    data = {}
    
    # Try to extract all attributes
    for attr in dir(item_data):
        if attr.startswith('_'):
            continue
        try:
            value = getattr(item_data, attr)
            if not callable(value) and not attr.startswith('__'):
                # Convert to serializable type
                try:
                    json.dumps({attr: value})
                    data[attr] = value
                except:
                    data[attr] = str(value)
        except:
            pass
    
    # Also try dict access
    try:
        if hasattr(item_data, 'items'):
            for k, v in item_data.items():
                try:
                    json.dumps({k: v})
                    data[f"dict_{k}"] = v
                except:
                    data[f"dict_{k}"] = str(v)
    except:
        pass
    
    json_append(category, item_id, data)
    cpp_append(f"[ITEM] {category}/{item_id}: {len(data)} attributes found")


def dump_proto(weapon_id, proto):
    """Dump prototype data"""
    data = {}
    
    important_attrs = [
        'id', 'equip_id', 'gun_id', 'name', 'quality',
        'skin_id', 'model_id', 'guise_id', 'equip_type',
        'melee_type', 'weapon_type', 'dlc_id',
        'skin_template_id', 'guise_template_id',
    ]
    
    for attr in important_attrs:
        try:
            if hasattr(proto, attr):
                value = getattr(proto, attr)
                data[attr] = value
        except:
            pass
    
    # Get all other attributes
    for attr in dir(proto):
        if attr.startswith('_') or attr in data:
            continue
        try:
            value = getattr(proto, attr)
            if not callable(value):
                try:
                    json.dumps({attr: value})
                    data[attr] = value
                except:
                    data[attr] = str(value)
        except:
            pass
    
    json_append("prototype_data", weapon_id, data)
    cpp_append(f"[PROTO] Weapon {weapon_id}: {data.get('name', 'unknown')} - {len(data)} attrs")


def dump_equip_item(weapon):
    """Dump data from an equipped weapon item"""
    data = {}
    
    attrs_to_check = [
        'equip_id', 'gun_id', 'equip_type', 'quality', 'skin_id',
        'guise_id', 'item_id', 'bp_id', 'owner_id', 'owner_name',
        'slot', 'count', 'max_stack', 'ammo',
        'is_melee', 'is_gun', 'is_heirloom',
        'spell_id', 'vice_spell_id', 'all_spell_id',
    ]
    
    for attr in attrs_to_check:
        try:
            if hasattr(weapon, attr):
                value = getattr(weapon, attr)
                data[attr] = value
        except:
            pass
    
    weapon_id = data.get('equip_id', data.get('gun_id', 'unknown'))
    json_append("equipped_weapons", weapon_id, data)
    cpp_append(f"[EQUIPPED] Weapon {weapon_id}: {data.get('owner_name', 'unknown')}")


def save_dump():
    """Save all dumped data to files"""
    try:
        # Save JSON
        json_path = os.path.join(os.path.dirname(__file__), "melee_skin_dump.json")
        with open(json_path, 'w', encoding='utf-8') as f:
            json.dump(json_data, f, indent=2, default=str, ensure_ascii=False)
        cpp_append(f"[SAVE] JSON saved to {json_path}")
        
        # Save C++ lines
        cpp_path = os.path.join(os.path.dirname(__file__), "melee_skin_dump.cpp")
        with open(cpp_path, 'w', encoding='utf-8') as f:
            f.write("// Melee Skin Dump\n")
            f.write(f"// Generated: {time.strftime('%Y-%m-%d %H:%M:%S')}\n\n")
            for line in cpp_lines:
                f.write(f"{line}\n")
        cpp_append(f"[SAVE] C++ lines saved to {cpp_path}")
        
        # Print summary
        cpp_append(f"\n[SUMMARY]")
        cpp_append(f"  Melee Weapons: {len(json_data.get('melee_weapons', {}))}")
        cpp_append(f"  Skin Special Attrs: {len(json_data.get('skin_special_attrs', {}))}")
        cpp_append(f"  Equip Case Registry: {len(json_data.get('equip_case_registry', {}))}")
        cpp_append(f"  Prototype Data: {len(json_data.get('prototype_data', {}))}")
        cpp_append(f"  Equipped Weapons: {len(json_data.get('equipped_weapons', {}))}")
        
    except Exception as e:
        cpp_append(f"[SAVE] Error saving dump: {e}")


# Auto-run
dump_melee_skins()