# Unix V6 x86 Port

A port of the historic Unix Sixth Edition kernel to the x86 architecture **with modern POSIX extensions**.

## Overview

This project is a modern port of the legendary Unix V6 operating system, originally
developed at Bell Labs in 1975 for the PDP-11 minicomputer. The kernel has been
ported to run on x86 (i386) hardware with **significant POSIX.1 compliance enhancements**.

### New: POSIX Support (2026)

We've implemented **30+ POSIX system calls** including:
- Process groups and sessions (`setpgid`, `setsid`, `waitpid`)
- Advanced file operations (`fcntl`, `dup2`, `mkdir`, `rmdir`)
- Directory streams (`opendir`, `readdir`, `closedir`)
- Modern signal handling (`sigaction`, `sigprocmask`)

**Current POSIX Compliance**: ~25-30% of POSIX.1-2001

See [docs/POSIX_ROADMAP.md](docs/POSIX_ROADMAP.md) for the complete implementation plan
and [docs/POSIX_IMPLEMENTATION.md](docs/POSIX_IMPLEMENTATION.md) for usage details.

## Directory Structure

The project follows a macOS/BSD-style directory layout:

```
unix-v6/
├── bin/                    # User commands and utilities
│   └── builtin/           # Shell built-in commands (ls, cd, pwd, etc.)
├── sbin/                   # System binaries
├── etc/                    # System configuration files
│   ├── passwd             # User database
│   ├── group              # Group database
│   ├── rc                 # System startup script
│   ├── ttys               # Terminal configuration
│   └── motd               # Message of the day
├── kernel/                 # Kernel source code
│   ├── include/           # Kernel headers
│   ├── drivers/           # Device drivers
│   │   ├── block/        # Block device drivers
│   │   └── char/         # Character device drivers
│   ├── fs/               # File system code (alternate)
│   ├── core/             # Core kernel functions (alternate)
│   └── sched/            # Scheduler code
├── lib/                    # System libraries
│   └── libsystem/        # Core system library
├── include/                # Public system headers
│   └── unix/             # Unix headers
├── arch/                   # Architecture-specific code
│   └── x86/              # x86 port
├── tools/                  # Build tools and scripts
├── var/                    # Variable data
│   ├── log/              # System logs
│   └── run/              # Runtime data
├── dev/                    # Device files (placeholder)
├── tmp/                    # Temporary files
└── docs/                   # Documentation
```

## Building

### Prerequisites

- Cross-compiler: `i686-elf-gcc`
- Assembler: `i686-elf-as`
- GRUB: `grub-mkrescue`
- QEMU: `qemu-system-i386`

### Quick Build

```bash
make           # Build userspace + kernel
make iso       # Create bootable ISO
make run       # Run in QEMU (serial)
```

### UEFI (IA32) in QEMU

```bash
make uefi-iso     # Create IA32 UEFI ISO (requires grub-mkrescue with i386-efi support)
make run-uefi     # Run in QEMU with OVMF IA32 firmware
```

If your OVMF IA32 firmware is in a non-standard path, set `OVMF_IA32` before running:
```bash
OVMF_IA32=/path/to/OVMF32.fd make run-uefi
```

See `docs/GETTING_STARTED.md` for the full build and extension guide.

### Userspace Programs

User programs live in `userspace/bin` and are compiled into flat binaries.
The ramdisk is populated from `userspace/ramdisk.manifest` during the build.
Example apps include `hello` and `netdemo` (network stub).

## Shell Commands

The userland shell supports:

| Command | Description |
|---------|-------------|
| `ls [path]` | List directory contents |
| `cd <dir>` | Change directory |
| `pwd` | Print working directory |
| `ps` | List processes |
| `echo <text>` | Echo text |
| `uname` | System information |
| `clear` | Clear screen |
| `help` | Show help |

## Historical References

- [Commentary on the Sixth Edition UNIX Operating System](http://www.lemis.com/grog/Documentation/Lions/) (Lions' Book)
- [The Unix Tree (Minnie's Home Page)](http://minnie.tuhs.org/cgi-bin/utree.pl)
- [Original V6 Source](http://www.tom-yam.or.jp/2238/src)

## License

See [LICENSE.txt](LICENSE.txt)
