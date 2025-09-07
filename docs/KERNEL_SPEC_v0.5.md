```markdown
# WSPOS Kernel 0.5 — Technical Specification (prototype)

Purpose
-------
This spec documents the core design decisions and how the kernel prototype maps to the WandraikSpiderOS architecture goals for the Beta 1 kernel.

Key Concepts
- Microkernel-hybrid prototype: tiny trusted core simulated in userspace; drivers and services as loadable modules (shared objects) that are dynamically verified and loaded.
- Staged init + Hibernation: a small fast-path restores a hibernation snapshot (if present) and presents the UI quickly while non-critical modules load in background.
- Module signing: runtime verification required; prototype uses sidecar .sig files with deterministic HMAC-style signatures. Production must use TPM-backed hybrid classical+post-quantum signatures and measured boot.
- PlayZone integration: modules intended to be non-privileged services; when porting to kernel mode, PlayZone-like container policies map to module capability restrictions and namespaces.
- Audio and critical subsystems: planned to be run in isolated, high-priority modules with real-time scheduling guarantees (future work).

Module API
- module_api.h defines the minimal ABI:
  - wsp_module_info symbol (name, version, author)
  - module_init() -> int
  - module_shutdown() -> void

Signing & Supply-chain
- Prototype signer: scripts/sign_module.py
- Signing policy must be enforced at runtime and in update pipeline.
- Future: integrate with TPM/secure element to store keys, and use hybrid PQ signatures to sign modules and verify them at load time.

Testing & Porting Notes
- This prototype uses dlopen() — when porting, replace with kernel loader that maps module code pages and sets capabilities.
- Replace cooperative scheduler with preemptive, priority-based scheduler.
- Hibernation snapshot currently simulated by checking a file; implement full image capture/restore with device quiesce, resume, and verification.

Operations
- Build: make -C kernel
- Sign modules: python3 scripts/sign_module.py kernel/modules/example_driver.so
- Run: ./kernel/kernel_sim ./kernel/resume.snapshot

Security Notes
- Do not rely on this prototype for security proofs. It is an engineering artifact to validate architecture interactions and developer workflows.
```