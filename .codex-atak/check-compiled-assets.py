"""Verify the installed ATAK_TEST artwork without launching Workbench."""
import hashlib
import json
import re
import sys
from pathlib import Path

repo = Path(__file__).resolve().parents[1]
root = Path(sys.argv[1]) if len(sys.argv) > 1 else repo / "Addon/ATAK_TEST"
manifest = json.loads((repo / "Documentation/Docs/asset-provenance.json.txt").read_text(encoding="utf-8-sig"))
for section in ("chest_mount", "handset_revision"):
    entries = manifest[section]["sha256"]
    if not entries:
        sys.exit(f"Empty manifest section: {section}")
    for name, digest in entries.items():
        if hashlib.sha256((root / name).read_bytes()).hexdigest() != digest.lower():
            sys.exit(f"SHA256 mismatch: {name}")
    print(section, len(entries), "SHA256 OK")

folder = root / "Assets/ATAK/ChestMount"
seen = set()
for material, surface in (("Hardware", "Metal"), ("Holder", "Black"), ("Rubber", "Rubber")):
    source = (folder / f"ATK_{material}.emat").read_text()
    for channel in ("BCR", "NMO"):
        texture = folder / f"ATK_{surface}_{channel}.edds"
        resource = texture.relative_to(root).as_posix()
        names = re.findall(r'^\s*Name\s+"([^"]+)"', Path(str(texture) + ".meta").read_text(), re.M)
        if not names or not re.fullmatch(r"\{[0-9A-Fa-f]{16}\}" + re.escape(resource), names[0]):
            sys.exit(f"Invalid metadata: {resource}")
        if re.findall(rf'^\s*{channel}Map\s+"([^"]+)"', source, re.M) != names[:1]:
            sys.exit(f"Incorrect resource in {material}: {resource}")
        if names[0][:18] in seen or not texture.stat().st_size:
            sys.exit(f"Duplicate GUID or empty texture: {resource}")
        seen.add(names[0][:18])
        print(material, names[0], "OK")

