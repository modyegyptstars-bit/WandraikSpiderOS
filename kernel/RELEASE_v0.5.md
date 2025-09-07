```markdown
# WSPOS Kernel 0.5 — Release Notes

Version: WSPOS Kernel 0.5 (WandraikSpiderOS Core Kernel — Milestone)

Release date: 2025-09-07

Summary
-------
This release advances the microkernel-hybrid simulation to v0.5. It focuses on a pragmatic, runnable user-space prototype that demonstrates core architectural primitives for WandraikSpiderOS:
- staged init with hibernation snapshot resume simulation (Instant Start + Resume),
- modular kernel with signed loadable modules and a runtime verification flow,
- minimal IPC and task scheduler simulation,
- module API and example driver module,
- developer tooling to sign modules and run the kernel simulation locally.

This is still a user-space prototype intended for developer validation, experimentation, and early integration testing. It is not a production kernel.

Highlights
- Staged init: the core presents a usable desktop quickly (simulated) while non-critical modules load in background threads.
- Hibernation snapshot simulation: supports resume-from-snapshot file to emulate instant resume behavior during staged init.
- Module signing/verification: runtime expects a paired .sig file for modules (signing tool included). Signing uses a deterministic HMAC-style placeholder for the prototype; replace with TPM-backed PQ signatures in later versions.
- Modular API: module lifecycle functions + metadata structure in kernel/module_api.h.
- Example signed driver module: modules/example_driver.c demonstrates the API and signing pipeline.
- Test harness: scripts/ and kernel/Makefile to build and run locally.

What’s included
- kernel/core.c            — kernel simulation (staged init, scheduler, module loader)
- kernel/module_api.h      — module interface for drivers/subsystems
- kernel/modules/example_driver.c — sample module built as a loadable object
- kernel/Makefile          — build/run targets
- scripts/sign_module.py   — prototype module signing utility
- kernel/CHANGELOG.md      — v0.5 changelog
- docs/KERNEL_SPEC_v0.5.md — spec and integration notes

Limitations / Known Issues
- This is a user-space simulation — interacting with real hardware, privileged contexts, or real kernel memory is not implemented.
- Module signature mechanism is a placeholder HMAC; replace with TPM-protected PQ signatures in production.
- IPC and scheduling are simplified and deterministic; not a real preemptive kernel.
- Hibernation is simulated via a snapshot file flag; real snapshotting requires kernel-level memory and device state capture.

Next steps (planned)
- Replace placeholder signing with TPM-backed, hybrid PQ signatures and runtime attestation.
- Implement a syscall/IPC surface with sandboxed userland services.
- Port critical kernel components into a small trusted runtime (Rust/C) and begin verification of the module loader in privileged context.
- Integrate real hibernation image capture & resume flow at kernel level.

Contact
- Maintainer: modyegyptstars-bit
```