```markdown
# Install & Test — Beta 1 (Developer guide)

This file contains step-by-step actions for testers and developers to validate Beta 1 locally.

Prerequisites
- Linux/macOS or WSL with:
  - git
  - gcc (for kernel sim)
  - python3.10+ and pip
  - virtualenv (recommended)

Steps
1. Clone or fetch the repo:
   git clone https://github.com/modyegyptstars-bit/WandraikSpiderOS.git
   cd WandraikSpiderOS
2. Create and checkout branch (if not pushed remotely):
   git checkout -b release/beta-1
3. Add the Beta files (docs/RELEASE_BETA1.md, CHANGELOG.md, scripts/create_release_tag.sh, docs/INSTALL_BETA1.md)
4. Build kernel simulation:
   make -C dev build-kernel
   ./dev/kernel_sim
   Expect logged lines about staged init and module loading.
5. Python services:
   python3 -m venv .venv
   source .venv/bin/activate
   pip install -r requirements.txt || pip install fastapi uvicorn numpy
   python3 userspace/spidersound_engine.py
   python3 arachnid/assistant_stub.py
6. Validate Arachnid:
   curl -X POST -H "Content-Type: application/json" -d '{"prompt":"test beta","modality":"text"}' http://127.0.0.1:8025/v1/assist
7. Package Beta tarball:
   make -C dev package-beta
   Inspect dist/wandraikspideros-beta1.tar.gz
8. Create release tag (optional):
   ./scripts/create_release_tag.sh origin main

Testing checklist (repeat before PR merge)
- Boot/resume simulation logs present
- SpiderSound callback runs without crashing for 60s
- Arachnid responds to simple prompts
- CIFS store_file produces consistent hashes for same file
- PlayZone JSON passes a JSON schema lint (if available)

If you encounter issues, open an issue with label `beta-1` and attach logs.
```