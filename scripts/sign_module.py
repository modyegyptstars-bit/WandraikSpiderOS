#!/usr/bin/env python3
"""
scripts/sign_module.py — Prototype module "signer"

Usage:
  python3 scripts/sign_module.py path/to/module.so

Produces a sidecar .sig file beside the module containing a prototype signature:
  signed-by:dev-proto-hmac-<hex>

This is intentionally a deterministic, reproducible placeholder for testing the loader.
Replace with a real signing pipeline (TPM hybrid PQ) for production.
"""

import sys
import hashlib
from pathlib import Path

def sign_module(path: Path, secret=b"dev-proto-secret"):
    if not path.exists():
        print("Module not found:", path)
        sys.exit(2)
    data = path.read_bytes()
    h = hashlib.sha256(secret + data).hexdigest()
    sig = f"signed-by:dev-proto-hmac-{h}\n"
    sig_path = path.with_suffix(path.suffix + ".sig")
    sig_path.write_text(sig)
    print("Wrote signature to", sig_path)

def main():
    if len(sys.argv) < 2:
        print("Usage: sign_module.py path/to/module.so")
        sys.exit(1)
    p = Path(sys.argv[1])
    sign_module(p)

if __name__ == "__main__":
    main()