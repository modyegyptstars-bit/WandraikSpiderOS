"""
CIFS VFS prototype: local-first, dedupe placeholder, conflict resolution hook.
This is an illustrative stub for unit testing and API design.
"""

import hashlib
import json
from pathlib import Path

STORE = Path("./cifs_store")
STORE.mkdir(exist_ok=True)

def hash_bytes(b: bytes) -> str:
    return hashlib.sha256(b).hexdigest()

def store_file(path: Path):
    data = path.read_bytes()
    key = hash_bytes(data)
    target = STORE / key
    if not target.exists():
        target.write_bytes(data)
    # metadata link
    meta = {"key": key, "orig_name": str(path), "size": len(data)}
    return meta

def sync_to_cloud(local_meta, provider="providerA"):
    # Placeholder: would interact with provider SDK, do dedupe, PQ encryption in real impl.
    print(f"[CIFS] sync: {local_meta['orig_name']} => {provider} (key {local_meta['key']})")
    return True