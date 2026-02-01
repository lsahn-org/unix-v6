# NetKit

NetKit provides a ready-to-copy user program and a character-device driver stub so you can prototype networking ideas quickly.

## What is included
- `user_program.c`: sends a message to `/dev/netloop` and prints the response.
- `netloop_driver.c`: a real character-device driver you can drop into the kernel to back `/dev/netloop`.

## Quick start
1) Copy `user_program.c` into `userspace/bin/<name>.c`.
2) Add `<name>` to `PROGS` and `BIN_SRCS` in `userspace/Makefile`.
3) Add an entry to `userspace/ramdisk.manifest`:
   `0100755 /bin/<name> build/userspace/<name>.bin`
4) Build with `make` at the repo root.

## Driver setup (real)
1) Copy `netloop_driver.c` into `kernel/drivers/char/netloop.c`.
2) Register it in `kernel/Makefile` (`DRIVER_SRCS`).
3) Map it to `/dev/netloop` in `kernel/drivers/block/ramdisk.c` (character device, major 1/minor 0).
4) Build with `make` and run in QEMU, then execute your NetKit user program.
