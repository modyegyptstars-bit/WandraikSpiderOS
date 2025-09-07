```markdown
```markdown
WandraikSpiderOS ISO Builder — README

Overview
--------
This builder produces a squashfs-based ISO containing the repository and a minimal live init script.
The ISO is meant for developer testing and contains the WandraikSpider prototype under /opt/wandraikspider.

Prerequisites (host where you run the builder)
- Bash shell
- squashfs-tools (mksquashfs, unsquashfs)
- rsync
- xorriso (recommended) OR genisoimage
- qemu (for testing, optional)

Build
1. Make the script executable:
   chmod +x scripts/create_wandraikspider_iso.sh

2. Run the script from repository root:
   scripts/create_wandraikspider_iso.sh

3. Result:
   dist/wandraikspideros-beta1.iso

Test (quick)
- See docs/ISO_TESTING.md for QEMU boot instructions using a host kernel/initrd.

Limitations
- ISO does not contain a kernel/initrd. Use a host kernel for testing or ask me to embed a kernel/initrd.
- The live init assumes a Python runtime in the boot environment; if absent, services won't auto-start.
- Intended for developer testing and demos only, not production.

If you want a fully standalone bootable ISO that includes a kernel and initrd, tell me whether:
- You want me to automatically download a small distro kernel/initrd and embed it, or
- You want the builder to create a minimal initramfs with BusyBox and embed a kernel you provide.

I'll implement the chosen option next.