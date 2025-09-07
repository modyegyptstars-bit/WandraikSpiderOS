```markdown
```markdown
WandraikSpiderOS — ISO Testing Notes

The generated ISO (dist/wandraikspideros-beta1.iso) contains a squashfs live root at /live/filesystem.squashfs and a minimal init script.
The ISO does NOT embed a Linux kernel or initrd. To boot the image in a VM (QEMU), provide a kernel and initrd from a compatible Linux distro.

Quick test with QEMU (example)
1. Identify a kernel and initrd on your host (Ubuntu example):
   - /boot/vmlinuz-<version>
   - /boot/initrd.img-<version>

2. Boot QEMU using the kernel and initrd and mount the ISO as a CD-ROM:
   qemu-system-x86_64 \
     -m 2048 \
     -kernel /boot/vmlinuz-<version> \
     -initrd /boot/initrd.img-<version> \
     -append "root=/dev/ram0 rw init=/init console=ttyS0" \
     -cdrom dist/wandraikspideros-beta1.iso \
     -nographic

Notes:
- The kernel/initrd pair must support an init that will search for /init on the squashfs root or you may need to adjust the kernel cmdline to mount the squashfs and run /init accordingly.
- If you want a turnkey live ISO (kernel+initrd embedded), I can extend the build script to download a small distro kernel/initrd or build an initramfs and embed them into the ISO.

If you don't have a compatible kernel/initrd handy, you can still:
- Mount the ISO on your host and inspect/copy the files.
- Extract live/filesystem.squashfs and chroot into it for testing (requires proper tools and kernel support).

Example: mount and inspect squashfs
mkdir /tmp/wsiso
sudo mount -o loop dist/wandraikspideros-beta1.iso /tmp/wsiso
unsquashfs -d /tmp/wsroot /tmp/wsiso/live/filesystem.squashfs
ls /tmp/wsroot/opt/wandraikspider
```