```markdown
# PR: Release Beta 1 — WandraikSpiderOS Deluxe

Summary
-------
This PR introduces Beta 1 release artifacts and documentation for WandraikSpiderOS Deluxe. It prepares the codebase for Beta testing by adding release notes, packaging scripts, and a changelog entry.

Files added/updated
- docs/RELEASE_BETA1.md (new)
- docs/INSTALL_BETA1.md (new)
- CHANGELOG.md (updated)
- scripts/create_release_tag.sh (new)
- dev/Makefile (package-beta target added)
- docs/ (other docs unchanged)

Testing performed
- Local smoke-tests documented in docs/INSTALL_BETA1.md.
- Kernel simulation and SpiderSound prototype are lightweight prototypes and should be validated by QA.

Merge checklist
- [ ] CI passes (unit tests + lint)
- [ ] Security scan performed on all new scripts
- [ ] Release tag created and release notes published on GitHub releases
- [ ] Beta testers notified with installation instructions

Notes
- This PR does not change the core prototype implementations beyond documentation and release packaging.