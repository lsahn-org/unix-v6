# Starter Kits

This collection hosts ready-to-copy starter code so you can ship new userspace programs or kernel drivers without rewriting the basics. Each kit is self-contained so you can maintain different flavors side by side (for example, `BaseKit` and `NetKit` below).

## Available kits
- `BaseKit/` – minimal user program & driver templates for general development.
- `NetKit/` – prefilled with a small network-focused program stub and matching driver skeleton.  Its sample uses the new `/dev/netloop` pseudo device so you can prototype packet flow without real hardware. Use or extend it when you are working on networking code.

You can add another kit by creating `kit/<YourKitName>/` and populating it with `user_program.c` and/or `driver_stub.c`.

## Add a user program
1) Copy `kit/<KitName>/user_program.c` to `userspace/bin/<name>.c`.
2) Update `PROGS` in `userspace/Makefile` to build `<name>`.
3) Register the binary in `userspace/ramdisk.manifest`:
   `0100755 /bin/<name> build/userspace/<name>.bin`
4) Rebuild the system with `make` from the repo root so the new binary is packaged.

## Add a driver
1) Copy `kit/<KitName>/driver_stub.c` into `kernel/drivers/<type>/<name>.c`.
2) Include the new source in `kernel/Makefile` (`KERNEL_SRCS` or `DRIVER_SRCS` as appropriate).
3) Rebuild (`make`) and deploy the updated kernel tree.

If you regularly work on a specific domain (e.g., networking), duplicate the kit folder, tailor the templates, and give it a descriptive name.
