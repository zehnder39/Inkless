#!/usr/bin/env python3
"""
Generates C++ headers exposing every file under a resources directory
as strongly-typed, nested-namespace IDs, plus a flat array mapping
each ID to its file path.

Usage:
    python DataTreeCreator.py <resources_dir> <ids_header_out> <paths_header_out>

Example:
    python DataTreeCreator.py ressources tex_ids.hpp tex_paths.hpp
"""

import os
import re
import sys

IMAGE_EXTENSIONS = ('.png', '.jpg', '.jpeg', '.bmp')

CPP_KEYWORDS = {
    "alignas", "alignof", "and", "asm", "auto", "bool", "break", "case",
    "catch", "char", "class", "const", "continue", "default", "delete",
    "do", "double", "else", "enum", "explicit", "export", "extern",
    "false", "float", "for", "friend", "goto", "if", "inline", "int",
    "long", "mutable", "namespace", "new", "operator", "private",
    "protected", "public", "register", "return", "short", "signed",
    "sizeof", "static", "struct", "switch", "template", "this", "throw",
    "true", "try", "typedef", "union", "unsigned", "using", "virtual",
    "void", "volatile", "while",
}


def sanitize(name: str, strip_ext: bool) -> str:
    """Turn a filesystem name into a valid C++ identifier."""
    if strip_ext:
        name = os.path.splitext(name)[0]
    name = re.sub(r'[^0-9a-zA-Z_]', '_', name)
    if not name or name[0].isdigit():
        name = '_' + name
    if name in CPP_KEYWORDS:
        name += '_'
    return name


def make_unique(candidate: str, used_set: set) -> str:
    """Generates a unique name within a specific scope set."""
    name = candidate
    i = 2
    while name in used_set:
        name = f"{candidate}_{i}"
        i += 1
    used_set.add(name)
    return name


def parse_meta_file(meta_path: str):
    """
    Parses a .atlasmeta file structured like:
      textureSize=32
      0=dirt
      1=grass
    """
    if not os.path.isfile(meta_path):
        return None, []

    texture_size = None
    tiles = []

    with open(meta_path, 'r', encoding='utf-8') as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith('#') or '=' not in line:
                continue

            key, val = [part.strip() for part in line.split('=', 1)]
            if key.lower() == 'texturesize':
                texture_size = val
            else:
                try:
                    idx = int(key)
                    tiles.append((idx, val))
                except ValueError:
                    pass

    tiles.sort(key=lambda x: x[0])
    return texture_size, tiles


class Walker:
    def __init__(self):
        self.next_id = 0             # Main texture vector counter
        self.atlas_next_id = 0       # Separate counter for individual atlas tile IDs
        self.registry = []           # list of (id, forward-slash relative path)

    def walk(self, disk_path: str, rel_parts: list, indent: int, out: list):
        pad = '    ' * indent
        entries = sorted(os.listdir(disk_path))
        files = [e for e in entries
                 if os.path.isfile(os.path.join(disk_path, e))
                 and e.lower().endswith(IMAGE_EXTENSIONS)]
        dirs = [e for e in entries
                if os.path.isdir(os.path.join(disk_path, e))]

        is_atlas_dir = any(p.lower() == 'atlas' for p in rel_parts)
        
        # Scoped collision tracking for the current namespace directory level
        local_scope_names = set()

        if files:
            if is_atlas_dir:
                for f in files:
                    rel_path = '/'.join(rel_parts + [f])

                    # Atlas texture is added to global registry but omitted from enum ID
                    self.registry.append((self.next_id, rel_path))
                    self.next_id += 1

                    # Look for corresponding .atlasmeta file
                    base_name = os.path.splitext(f)[0]
                    meta_path = os.path.join(disk_path, base_name + '.atlasmeta')
                    _, tiles = parse_meta_file(meta_path)

                    if tiles:
                        # Enum name is unique within local_scope_names (allows enum ground inside namespace ground)
                        enum_name = make_unique(sanitize(f, strip_ext=True), local_scope_names)
                        out.append(f'{pad}enum class {enum_name} : uint16_t {{')
                        
                        # Scope set specifically for tile members inside this enum
                        enum_members = set()
                        for _, tile_name in tiles:
                            member = make_unique(sanitize(tile_name, strip_ext=False), enum_members)
                            out.append(f'{pad}    {member} = {self.atlas_next_id},')
                            self.atlas_next_id += 1
                        out.append(f'{pad}}};')
            else:
                out.append(f'{pad}enum class ID : uint16_t {{')
                enum_members = set()
                for f in files:
                    member = make_unique(sanitize(f, strip_ext=True), enum_members)
                    rel_path = '/'.join(rel_parts + [f])
                    out.append(f'{pad}    {member} = {self.next_id},')
                    self.registry.append((self.next_id, rel_path))
                    self.next_id += 1
                out.append(f'{pad}}};')

        for d in dirs:
            ns = make_unique(sanitize(d, strip_ext=False), local_scope_names)
            out.append(f'{pad}namespace {ns} {{')
            self.walk(os.path.join(disk_path, d), rel_parts + [d], indent + 1, out)
            out.append(f'{pad}}}')


def main():
    if len(sys.argv) != 4:
        print(__doc__)
        sys.exit(1)

    resources_dir, ids_out, paths_out = sys.argv[1], sys.argv[2], sys.argv[3]

    if not os.path.isdir(resources_dir):
        print(f"error: '{resources_dir}' is not a directory")
        sys.exit(1)

    walker = Walker()
    body = []
    walker.walk(resources_dir, [resources_dir], indent=1, out=body)

    # --- ids header: the namespace/enum tree ---
    with open(ids_out, 'w') as f:
        f.write('// AUTO-GENERATED by DataTreeCreator.py — do not edit by hand.\n')
        f.write('#pragma once\n#include <cstdint>\n\n')
        f.write('namespace Data {\n')
        f.write('\n'.join(body))
        f.write('\n}\n')

    # --- paths header: flat, index-aligned table ---
    with open(paths_out, 'w') as f:
        f.write('// AUTO-GENERATED by DataTreeCreator.py — do not edit by hand.\n')
        f.write('#pragma once\n#include <array>\n#include <string_view>\n\n')
        f.write(f'inline constexpr std::array<std::string_view, {walker.next_id}> resourcePaths = {{\n')
        for _, path in sorted(walker.registry):
            f.write(f'    "{path}",\n')
        f.write('};\n')

    print(f"Generated {walker.next_id} texture paths and {walker.atlas_next_id} atlas tile IDs -> {ids_out}, {paths_out}")


if __name__ == '__main__':
    main()