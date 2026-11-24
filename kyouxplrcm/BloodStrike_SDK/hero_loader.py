import sys

OUTPUT_FILE = "dump_hero_skins_REAL.txt"
DEBUG_LOG = "hero_dump_debug.txt"

def clean_skin_name(raw_name, hero_name=""):
    """Clean up skin names for display."""
    if raw_name is None:
        return None

    clean_name = str(raw_name)

    # Remove hero name prefix if present
    prefixes_to_remove = [
        f"{hero_name} - ",
        f"{hero_name.upper()} - ",
        f"{hero_name.lower()} - ",
        f"{hero_name.capitalize()} - ",
    ]

    for prefix in prefixes_to_remove:
        if clean_name.startswith(prefix):
            clean_name = clean_name[len(prefix):]
            break

    if " - " in clean_name:
        parts = clean_name.split(" - ")
        if len(parts) > 1:
            clean_name = " - ".join(parts[1:])

    clean_name = (
        clean_name.replace("（占位）", "")
        .replace("(占位)", "")
        .replace("占位", "")
        .replace('"', "'")
        .strip()
    )

    return clean_name if clean_name else None


def dump_hero_skins():
    print("=" * 80)
    print("BLOODSTRIKE STRIKER (HERO) SKIN DUMPER")
    print("=" * 80)

    try:
        import gclient.data.hero_data as hdb
        import gclient.data.hero_skin_data as sdb
    except ImportError as e:
        print(f"Failed to import game data modules: {e}")
        return

    debug_lines = []

    hero_registry = {}
    debug_lines.append("=== HERO DATA DEBUG DUMP ===\n")
    
    if hasattr(hdb, "data"):
        for hero_id, info in sorted(hdb.data.items()):
            try:
                hero_name = info.get("name", info.get("hero_name", f"Hero_{hero_id}"))
                hero_registry[hero_id] = hero_name
                debug_lines.append(f"Hero ID: {hero_id:3d}, Name: {hero_name}")
            except Exception as e:
                debug_lines.append(f"Error reading hero {hero_id}: {e}")

    hero_skins = {} # hero_id -> list of (skin_name, skin_id)
    real_skins_found = 0
    unmapped_skins = 0

    debug_lines.append("\n=== SKIN MAPPING DEBUG ===")

    if hasattr(sdb, "data"):
        first_item = True
        first_skin = True
        for h_id, skins_dict in sdb.data.items():
            try:
                if first_item:
                    debug_lines.append(f"First item h_id: {h_id}")
                    if isinstance(skins_dict, dict):
                        debug_lines.append(f"First item skin keys: {list(skins_dict.keys())}")
                    first_item = False

                if not isinstance(skins_dict, dict):
                    # In case the structure is unexpected
                    debug_lines.append(f"Skipping h_id {h_id} as skins_dict is {type(skins_dict)}")
                    continue

                for s_id, s_info in skins_dict.items():
                    if first_skin:
                        if isinstance(s_info, dict):
                            debug_lines.append(f"First s_info dict keys: {list(s_info.keys())}")
                        else:
                            attrs = [a for a in dir(s_info) if not a.startswith('_')]
                            debug_lines.append(f"First s_info object attrs: {attrs}")
                        first_skin = False

                    skin_name = None
                    if isinstance(s_info, dict):
                        skin_name = s_info.get("name", s_info.get("skin_name", s_info.get("suit_name", s_info.get("desc"))))
                    else:
                        # Try object attributes
                        skin_name = getattr(s_info, "name", getattr(s_info, "skin_name", getattr(s_info, "suit_name", getattr(s_info, "desc", None))))

                    if not skin_name:
                        skin_name = f"Skin_{s_id}"

                    h_name = hero_registry.get(h_id, "UnknownHero")
                    clean_name = clean_skin_name(skin_name, h_name)
                    if not clean_name:
                        clean_name = f"Skin_{s_id}"

                    hero_skins.setdefault(h_id, []).append((clean_name, int(s_id)))
                    real_skins_found += 1
                
            except Exception as e:
                debug_lines.append(f"Error parsing h_id {h_id}: {e}")
                continue

    debug_lines.append(f"Total valid skins found: {real_skins_found}")

    cpp = []
    cpp.append("#pragma once")
    cpp.append("#include <map>")
    cpp.append("#include <string>")
    cpp.append("")
    cpp.append("static std::map<std::string, std::map<int, std::string>> hero_skins = {")

    total_skins = 0
    hero_entries = []
    
    for hero_id in sorted(hero_skins.keys()):
        display_name = hero_registry.get(hero_id, f"UNKNOWN_{hero_id}")
        skins = hero_skins[hero_id]
        skins.sort(key=lambda x: x[1])

        seen = set()
        unique = []
        for name, sid in skins:
            if sid not in seen:
                seen.add(sid)
                unique.append((name, sid))

        total_skins += len(unique)

        lines = []
        lines.append(f"    {{")
        lines.append(f'        "{display_name}",')
        lines.append(f"        {{")

        skin_entries = []
        has_default = any(sid == 0 for _, sid in unique)
        if not has_default:
            skin_entries.append('            {0, "Default"}')
        
        for name, sid in unique:
            safe_name = name.replace('"', '\\"').replace("\\", "\\\\")
            skin_entries.append(f'            {{{sid}, "{safe_name}"}}')

        lines.append(",\n".join(skin_entries))
        lines.append(f"        }}")
        lines.append(f"    }}")

        hero_entries.append("\n".join(lines))

    cpp.append(",\n".join(hero_entries))
    cpp.append("};")

    with open(OUTPUT_FILE, "w", encoding="utf-8") as f:
        f.write("\n".join(cpp))

    with open(DEBUG_LOG, "w", encoding="utf-8") as f:
        f.write("\n".join(debug_lines))

    print(f"\nSaved C++ Map: {OUTPUT_FILE}")
    print(f"Saved Debug Log: {DEBUG_LOG}")
    print(f"Total Skins Exported: {total_skins}")

if __name__ == "__main__":
    dump_hero_skins()
