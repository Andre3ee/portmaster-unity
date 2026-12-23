#!/usr/bin/env python3
"""Make a copy of your FR Legends base.apk with invisible driving buttons.

usage: python3 hide_buttons.py base.apk base_hidden.apk
"""
import math
import os
import sys
import tempfile
import zipfile

import UnityPy

BUTTONS = {f"FR-UI-ICONS-2_{n}" for n in (15, 16, 17, 18, 19)}
PREFIX = "assets/bin/Data/"

if len(sys.argv) != 3 or os.path.abspath(sys.argv[1]) == os.path.abspath(sys.argv[2]):
    sys.exit(__doc__)
apk_in, apk_out = sys.argv[1:]

with zipfile.ZipFile(apk_in) as source, tempfile.TemporaryDirectory() as tmp:
    names = set(source.namelist())
    source.extractall(tmp, [n for n in names if n.startswith(PREFIX)])
    data_dir = os.path.join(tmp, "assets", "bin", "Data")
    env = UnityPy.load(data_dir)

    textures = {}
    hidden = 0
    for obj in env.objects:
        if obj.type.name != "Sprite":
            continue
        sprite = obj.read()
        if sprite.m_Name not in BUTTONS:
            continue
        texture = sprite.m_RD.texture.read()
        key = (texture.object_reader.assets_file.name, texture.object_reader.path_id)
        if key not in textures:
            textures[key] = [texture, texture.image.convert("RGBA")]
        image = textures[key][1]
        rect = sprite.m_RD.textureRect
        box = (math.floor(rect.x), image.height - math.ceil(rect.y + rect.height),
               math.ceil(rect.x + rect.width), image.height - math.floor(rect.y))
        part = image.crop(box)
        part.putalpha(0)
        image.paste(part, box)
        hidden += 1
    if hidden != len(BUTTONS):
        sys.exit(f"found {hidden} of {len(BUTTONS)} buttons: is this FR Legends 0.4.7?")
    for texture, image in textures.values():
        texture.image = image
        texture.save()

    changed, removed, added = {}, set(), []
    for path, asset in env.files.items():
        if not getattr(asset, "is_changed", False):
            continue
        entry = PREFIX + os.path.relpath(path, data_dir).replace(os.sep, "/")
        data = asset.save()
        parts = []
        while f"{entry}.split{len(parts)}" in names:
            parts.append(f"{entry}.split{len(parts)}")
        if entry in names:
            changed[entry] = data
        elif parts:
            old = source.getinfo(parts[0])
            chunks = [data[i:i + old.file_size] for i in range(0, len(data), old.file_size)]
            for i, chunk in enumerate(chunks):
                if i < len(parts):
                    changed[parts[i]] = chunk
                else:
                    info = zipfile.ZipInfo(f"{entry}.split{i}", old.date_time)
                    info.compress_type = old.compress_type
                    added.append((info, chunk))
            removed.update(parts[len(chunks):])
        else:
            sys.exit(f"cannot find {entry} in the APK")
    if not changed:
        sys.exit("nothing was changed")

    with zipfile.ZipFile(apk_out, "w") as target:
        for info in source.infolist():
            if info.filename in removed:
                continue
            data = changed.get(info.filename)
            target.writestr(info, source.read(info.filename) if data is None else data,
                            compress_type=info.compress_type)
        for info, data in added:
            target.writestr(info, data, compress_type=info.compress_type)

print("created", apk_out)
