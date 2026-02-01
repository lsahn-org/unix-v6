# POSIX Support Implementation

This directory contains the POSIX compliance layer for Unix V6 x86 Port.

## Overview

We've begun implementing POSIX.1 (IEEE Std 1003.1) compliance to allow modern Unix software to run on this Unix V6 port. This is an ongoing effort - see [POSIX_ROADMAP.md](POSIX_ROADMAP.md) for the complete plan.

## Currently Implemented Features

### Process Management (Phase 1 - Partial)

✅ **Implemented:**
- `waitpid()` - Wait for specific child process with options
- `getppid()` - Get parent process ID
- `getpgrp()` - Get process group ID
- `setpgid()` - Set process group ID
- `setsid()` - Create new session
- `geteuid()`, `getegid()` - Get effective user/group IDs
- `pause()` - Wait for signal
- `alarm()` - Schedule alarm signal

❌ **Not Yet Implemented:**
- `_exit()`, `sleep()`, `getgroups()`, `setgroups()`

### File Operations (Phase 1 - Partial)

✅ **Implemented:**
- `dup2()` - Duplicate to specific file descriptor
- `fcntl()` - File control (basic F_DUPFD, F_GETFD, F_SETFD, F_GETFL)
- `access()` - Check file accessibility
- `umask()` - Set file creation mask
- `mkdir()` - Create directory
- `rmdir()` - Remove directory
- `getcwd()` - Get current working directory (simplified)

❌ **Not Yet Implemented:**
- `symlink()`, `readlink()`, `rename()`, `truncate()`, `ftruncate()`
- `fsync()`, `fdatasync()`, `chroot()`, `fchdir()`, `fchown()`, `fchmod()`
- Full `fcntl()` support (locking, async I/O)

### Directory Operations (Phase 1 - Basic)

✅ **Implemented:**
- `opendir()` - Open directory stream
- `readdir()` - Read directory entry
- `closedir()` - Close directory stream
- `rewinddir()` - Reset directory stream

❌ **Not Yet Implemented:**
- `telldir()`, `seekdir()`, `readdir_r()`

### Signal Handling (Phase 1 - Basic)

✅ **Implemented:**
- `sigaction()` - Set signal action (basic)
- `sigprocmask()` - Block/unblock signals (skeleton)
- `sigpending()` - Get pending signals (skeleton)
- `sigsuspend()` - Wait for signal with mask (skeleton)
- `raise()` - Send signal to self
- Signal set operations: `sigemptyset()`, `sigfillset()`, `sigaddset()`, `sigdelset()`, `sigismember()`

❌ **Not Yet Implemented:**
- Full signal masking and queuing
- Real-time signals
- `sigaltstack()`

## Header Files

### POSIX Headers Created:
- `<unix/unistd.h>` - POSIX operating system API
- `<unix/fcntl.h>` - File control definitions
- `<unix/dirent.h>` - Directory entries
- `<unix/signal.h>` - POSIX signals
- `<unix/wait.h>` - Process wait

### Usage Example:

```c
#include <unix/unistd.h>
#include <unix/fcntl.h>
#include <unix/signal.h>
#include <unix/wait.h>

int main() {
    pid_t pid = fork();
    
    if (pid == 0) {
        /* Child process */
        execl("/bin/ls", "ls", "-l", NULL);
        _exit(1);
    } else {
        /* Parent process */
        int status;
        waitpid(pid, &status, 0);
        
        if (WIFEXITED(status)) {
            printf("Child exited with status %d\n", WEXITSTATUS(status));
        }
    }
    
    return 0;
}
```

## System Call Numbers

The new POSIX system calls are numbered starting at 64:

| Number | System Call      | Description                    |
|--------|------------------|--------------------------------|
| 64     | `waitpid`        | Wait for specific child        |
| 65     | `getppid`        | Get parent process ID          |
| 66     | `getpgrp`        | Get process group ID           |
| 67     | `setpgid`        | Set process group ID           |
| 68     | `setsid`         | Create new session             |
| 69     | `geteuid`        | Get effective user ID          |
| 70     | `getegid`        | Get effective group ID         |
| 71     | `dup2`           | Duplicate file descriptor      |
| 72     | `fcntl`          | File control                   |
| 73     | `access`         | Check file accessibility       |
| 74     | `umask`          | Set file creation mask         |
| 75     | `mkdir`          | Create directory               |
| 76     | `rmdir`          | Remove directory               |
| 77     | `getcwd`         | Get current directory          |
| 78     | `pause`          | Wait for signal                |
| 79     | `alarm`          | Schedule alarm                 |
| 80     | `opendir`        | Open directory stream          |
| 81     | `readdir`        | Read directory entry           |
| 82     | `closedir`       | Close directory stream         |
| 83     | `rewinddir`      | Reset directory stream         |
| 84-88  | Signal set ops   | sigemptyset, etc.              |
| 89     | `sigaction`      | Set signal action              |
| 90     | `sigprocmask`    | Block/unblock signals          |
| 91     | `sigpending`     | Get pending signals            |
| 92     | `sigsuspend`     | Wait for signal with mask      |
| 93     | `raise`          | Send signal to self            |

## Source Files

### Kernel Implementation:
- `kernel/posix.c` - Main POSIX system call implementations
- `kernel/dirent.c` - Directory stream operations
- `kernel/posix_sig.c` - POSIX signal handling
- `kernel/sysent.c` - Extended system call table

### Userspace Library:
- `userspace/posix_syscalls.c` - System call wrappers

### Test Programs:
- `userspace/bin/posix_test.c` - POSIX features test program

## Testing

### Build and Run Test:

```bash
# Build kernel with POSIX support
cd /workspaces/unix-v6
make clean
make

# Create ISO
make iso

# Run in QEMU
make run
```

### Run POSIX Test Program:

Once booted, at the shell prompt:
```
/bin/posix_test
```

This will test:
1. Process IDs (getpid, getppid, getpgrp)
2. User/Group IDs (getuid, geteuid, getgid, getegid)
3. Directory operations (getcwd, mkdir, rmdir)
4. Fork/waitpid
5. File descriptor operations (dup2)
6. Alarm signals

## Current Limitations

### Known Issues:
1. **Signal masking not fully implemented** - sigprocmask() is a skeleton
2. **getcwd() simplified** - Always returns "/" currently
3. **No symbolic link support** - symlink() and readlink() not implemented
4. **Directory streams limited** - Maximum 16 concurrent open directories
5. **fcntl() partial** - File locking not implemented
6. **No thread support** - pthreads not implemented (Phase 4)
7. **No networking** - Sockets not implemented (Phase 3)

### Performance:
- Directory operations use simple linear buffers
- No optimization for large directories
- Signal handling has minimal overhead

## Next Steps

See [../docs/POSIX_ROADMAP.md](../docs/POSIX_ROADMAP.md) for the complete implementation plan.

### Immediate Priorities (Next 2-4 Weeks):
1. Complete signal masking implementation
2. Implement `_exit()` and `sleep()`
3. Add symbolic link support
4. Implement `rename()`, `truncate()`
5. Improve `getcwd()` to return actual path
6. Add termios support for terminal I/O

### Medium-term Goals (2-3 Months):
1. Implement select() and poll() for I/O multiplexing
2. Add memory mapping (mmap/munmap)
3. Implement POSIX IPC (message queues, semaphores)
4. Create POSIX-compliant shell
5. Port standard utilities (grep, sed, awk)

### Long-term Goals (6-12 Months):
1. Full POSIX.1-2001 compliance
2. Thread support (pthreads)
3. Networking (POSIX sockets)
4. Real-time extensions
5. Pass POSIX conformance test suite

## Contributing

When adding new POSIX features:

1. **Add system call to kernel:**
   - Implement in appropriate file (posix.c, posix_sig.c, etc.)
   - Add declaration to `kernel/sysent.c`
   - Add entry to system call table

2. **Add userspace wrapper:**
   - Add wrapper function to `userspace/posix_syscalls.c`
   - Define system call number

3. **Update headers:**
   - Add prototypes to appropriate header in `include/unix/`

4. **Add tests:**
   - Create or update test in `userspace/bin/`
   - Document in this README

5. **Update documentation:**
   - Update [POSIX_ROADMAP.md](../docs/POSIX_ROADMAP.md) progress
   - Add usage examples
   - Document limitations

## References

- POSIX.1-2001 Standard: IEEE Std 1003.1-2001
- Single UNIX Specification Version 3 (SUSv3)
- Linux man pages: https://man7.org/linux/man-pages/
- xv6 implementation: https://github.com/mit-pdos/xv6-public
- Advanced Programming in the UNIX Environment (Stevens)

## License

This POSIX compatibility layer follows the same license as the main Unix V6 x86 Port project. See [../LICENSE.txt](../LICENSE.txt) for details.
