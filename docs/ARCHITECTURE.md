```markdown
# WandraikSpiderOS — Architecture Notes (Starter)

This document captures a concise mapping from the deluxe feature set to a pragmatic modular implementation plan for engineering teams.

1. Kernel (microkernel-hybrid)
   - Minimal trusted core with IPC primitives and process isolation.
   - Loadable, signed modules for drivers and subsystems.
   - Staged-init path: core/resume -> present UI -> load optional modules.

2. PlayZone (sandbox runtime)
   - Policy-driven container runtime with GPU passthrough and device mediation.
   - Enforce seccomp/namespace policy, signed images, and snapshot lifecycle.

3. SpiderSound (system audio)
   - Dedicated DSP scheduler (real-time thread) with plugin bridge for VST/AU.
   - Per-app routes, global chain, and safety limiter for extreme effects.

4. CIFS (Cloud-Integrated FS)
   - Local-first store with deduplication, PQ encryption, and AI-assisted conflict merges.

5. Arachnid AI
   - On-device model runtime for responsive tasks; federated learning optional.

Security
- TPM-backed secure boot, module signing, hybrid PQ crypto, and least-privilege capabilities.

Developer APIs
- Audio SDK (C ABI), Theme SDK (declarative), PlayZone policy DSL, Arachnid skill API.

Roadmap & milestones are in docs/ROADMAP.md
```