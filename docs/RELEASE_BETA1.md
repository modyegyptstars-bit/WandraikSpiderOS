```markdown
# WandraikSpiderOS — Deluxe Beta 1

Version: Beta 1 (2025-09-07)

Overview
--------
WandraikSpiderOS Deluxe Beta 1 is the first public beta focused on validation of core subsystems in a developer/tester environment. This release packages the starter repository skeleton into a reproducible snapshot and adds Beta-specific artifacts, test guidance, and known-issues.

Included components (prototype-level)
- Kernel simulation: kernel/skeleton.c (staged-init simulation, module loader stub with signature check)
- SpiderSound prototype: userspace/spidersound_engine.py (low-latency callback loop prototype)
- Arachnid assistant stub: arachnid/assistant_stub.py (FastAPI-based on-device assistant scaffold)
- PlayZone policy example: playzone/policy.json
- CIFS VFS prototype: cifs/vfs.py
- Universal package manager spec: pkgmgr/spec.yaml
- Developer artifacts: userspace/audio_sdk.h, docs, and dev/Makefile
- Release files: docs/INSTALL_BETA1.md, docs/RELEASE_BETA1.md, scripts/create_release_tag.sh

Goals for Beta 1
- Validate boot/resume staged-init flow in the kernel simulation.
- Validate SpiderSound prototype real-time behavior and plugin chain contract.
- Validate Arachnid API endpoints and local inference stub.
- Validate PlayZone policy schema and sandbox runtime concepts.
- Provide an actionable test checklist and packaging scripts for testers.

Important notes
- This is a developer/tester beta. Most components are prototypes or stubs intended for iterative engineering.
- Do not consider this ready for production deployment or end-users—security hardening, PQ crypto integration, and signed module enforcement are still in progress.

How to get Beta 1 locally
1. Clone repository (or create branch `release/beta-1` and add these files).
2. Build/run the kernel simulation:
   - gcc -O2 kernel/skeleton.c -o dev/kernel_sim
   - ./dev/kernel_sim
3. Run SpiderSound prototype:
   - python3 userspace/spidersound_engine.py
4. Run Arachnid stub:
   - python3 arachnid/assistant_stub.py
   - POST to http://127.0.0.1:8025/v1/assist with JSON {"prompt":"hello"}
5. Run basic CIFS store tests:
   - python3 -c "from cifs.vfs import store_file; print(store_file(__import__('pathlib').Path('README.md')))"

Known issues & limitations
- Module signing is a stub: only the "signed" signature string is accepted.
- SpiderSound is a Python prototype—real-time guarantees are limited by the host OS and Python interpreter.
- No real PQ crypto or TPM-backed keys in this beta—placeholders only.
- PlayZone runtime not integrated with an OCI runtime—policy JSON is a design artifact.

Testing checklist
- [ ] Boot/resume: run kernel simulation and observe staged init messages.
- [ ] Audio loop: start SpiderSound, add a plugin chain, verify callback logs.
- [ ] Assistant: POST queries to Arachnid stub and validate responses.
- [ ] PlayZone policy validation: lint JSON and test sandbox profiles manually.
- [ ] CIFS store: store sample files and confirm dedupe behavior (hash-based).

Contributing & Feedback
- Please open issues or PRs in the repository with the `beta-1` label for bugs, test results, or UX notes.
- For security issues, please follow the repository's security disclosure process.

Contact
- Maintainer: modyegyptstars-bit (via repository)
```