```markdown
# Developer API Examples

Audio SDK (C)
- See userspace/audio_sdk.h for minimal ABI.
- Host loads plugin, calls initialize(), then repeatedly calls process() with audio buffers.

PlayZone Policy
- See playzone/policy.json for an example policy. Policies control CPU/memory, device mediation, and snapshot behavior.

Arachnid
- HTTP POST /v1/assist with JSON { "prompt": "...", "modality": "text" }

CIFS
- store_file(Path) returns metadata; sync_to_cloud() is a placeholder for provider integrations.
```