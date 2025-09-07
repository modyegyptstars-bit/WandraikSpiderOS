# Changelog

All notable changes to this project will be documented in this file.

## [Unreleased]

## [Beta 1] - 2025-09-07
### Added
- Initial Beta 1 release artifacts for WandraikSpiderOS Deluxe:
  - kernel simulation (staged init + module loader stub)
  - SpiderSound prototype (user-space low-latency callback loop)
  - Arachnid assistant stub (FastAPI)
  - PlayZone policy example and sandbox schema
  - CIFS VFS prototype and dedupe placeholder
  - Universal package manager specification (pkgmgr/spec.yaml)
  - Developer SDK header: userspace/audio_sdk.h
  - Packaging and tagging scripts for creating Beta release
### Known Issues
- Module signature verification is a placeholder and not secure.
- Prototype components are not hardened; performance/security tests required.