# POSIX Compliance Roadmap for Unix V6 x86 Port

## Executive Summary

Full POSIX compliance is a multi-year effort requiring implementation of hundreds of APIs and system calls. This document outlines a phased approach to achieve **POSIX.1 (IEEE Std 1003.1)** baseline compliance, focusing on the most critical features first.

**Current Status**: ~15% POSIX compliant (basic Unix V6 syscalls only)  
**Target**: POSIX.1-2001 baseline (essential APIs)  
**Estimated Effort**: 6-12 months for Phase 1-3

## POSIX Standards Overview

- **POSIX.1**: Core system interface (process, files, I/O)
- **POSIX.1b**: Real-time extensions
- **POSIX.1c**: Threads (pthreads)
- **POSIX.2**: Shell and utilities

## Phase 1: Core POSIX.1 System Calls (Priority: CRITICAL)

### 1.1 Process Management (Currently: 40% complete)

#### Existing (Unix V6)
- ✅ `fork()` - Create process
- ✅ `exit()` - Terminate process  
- ✅ `wait()` - Wait for child (basic)
- ✅ `exec()` - Execute program
- ✅ `getpid()` - Get process ID
- ✅ `getuid()`, `getgid()` - Get IDs
- ✅ `setuid()`, `setgid()` - Set IDs
- ✅ `kill()` - Send signal

#### Missing (POSIX Required)
- ❌ `waitpid()` - Wait for specific child with options
- ❌ `getppid()` - Get parent process ID
- ❌ `geteuid()`, `getegid()` - Get effective IDs
- ❌ `seteuid()`, `setegid()` - Set effective IDs
- ❌ `getgroups()`, `setgroups()` - Supplementary groups
- ❌ `setsid()` - Create session
- ❌ `setpgid()`, `getpgid()` - Process groups
- ❌ `getpgrp()` - Get process group
- ❌ `pause()` - Wait for signal
- ❌ `alarm()` - Schedule alarm signal
- ❌ `sleep()` - Sleep for seconds
- ❌ `_exit()` - Exit without cleanup

### 1.2 File Operations (Currently: 50% complete)

#### Existing (Unix V6)
- ✅ `open()` - Open file
- ✅ `close()` - Close file
- ✅ `read()` - Read from file
- ✅ `write()` - Write to file
- ✅ `creat()` - Create file
- ✅ `link()` - Create hard link
- ✅ `unlink()` - Remove file
- ✅ `chdir()` - Change directory
- ✅ `chmod()` - Change mode
- ✅ `chown()` - Change owner
- ✅ `stat()`, `fstat()` - File status
- ✅ `lseek()` - Seek (as `seek()`)
- ✅ `dup()` - Duplicate file descriptor
- ✅ `pipe()` - Create pipe
- ✅ `mknod()` - Make device node

#### Missing (POSIX Required)
- ❌ `fcntl()` - File control (flags, locking)
- ❌ `ioctl()` - Device control
- ❌ `umask()` - Set file creation mask
- ❌ `access()` - Check file accessibility
- ❌ `dup2()` - Duplicate to specific FD
- ❌ `fsync()` - Synchronize file
- ❌ `truncate()`, `ftruncate()` - Truncate file
- ❌ `symlink()`, `readlink()` - Symbolic links
- ❌ `rename()` - Rename file
- ❌ `mkdir()` - Create directory
- ❌ `rmdir()` - Remove directory
- ❌ `getcwd()` - Get current directory
- ❌ `chroot()` - Change root directory
- ❌ `utime()` - Set file times
- ❌ `pathconf()`, `fpathconf()` - Get path limits

### 1.3 Directory Operations (Currently: 0% complete)

- ❌ `opendir()` - Open directory stream
- ❌ `readdir()` - Read directory entry
- ❌ `closedir()` - Close directory stream
- ❌ `rewinddir()` - Reset directory stream
- ❌ `telldir()` - Get directory position
- ❌ `seekdir()` - Set directory position

### 1.4 Signal Handling (Currently: 20% complete)

#### Existing (Unix V6)
- ✅ `signal()` - Basic signal handler (V6 style)
- ✅ `kill()` - Send signal

#### Missing (POSIX Required)
- ❌ `sigaction()` - Advanced signal handling
- ❌ `sigprocmask()` - Block signals
- ❌ `sigpending()` - Check pending signals
- ❌ `sigsuspend()` - Wait for signal
- ❌ `sigset_t` operations (`sigemptyset()`, `sigfillset()`, etc.)
- ❌ `raise()` - Send signal to self
- ❌ Support for additional POSIX signals (SIGSTOP, SIGCONT, etc.)

### 1.5 Terminal I/O (Currently: 10% complete)

#### Existing (Unix V6)
- ✅ `stty()`, `gtty()` - Basic terminal control (V6 style)

#### Missing (POSIX Required)
- ❌ `tcgetattr()` - Get terminal attributes
- ❌ `tcsetattr()` - Set terminal attributes
- ❌ `tcsendbreak()` - Send break
- ❌ `tcdrain()` - Wait for output
- ❌ `tcflush()` - Flush I/O
- ❌ `tcflow()` - Flow control
- ❌ `cfgetispeed()`, `cfgetospeed()` - Get baud rate
- ❌ `cfsetispeed()`, `cfsetospeed()` - Set baud rate
- ❌ `tcgetpgrp()`, `tcsetpgrp()` - Terminal process group
- ❌ `isatty()`, `ttyname()` - Terminal queries
- ❌ Full `termios` structure support

### 1.6 Time Operations (Currently: 30% complete)

#### Existing (Unix V6)
- ✅ `time()` - Get current time (basic)
- ✅ `stime()` - Set time

#### Missing (POSIX Required)
- ❌ `gettimeofday()` - Get time with microseconds
- ❌ `clock_gettime()` - High-resolution time
- ❌ `clock_settime()` - Set high-resolution time
- ❌ `clock_getres()` - Get clock resolution
- ❌ `nanosleep()` - Sleep with nanosecond precision
- ❌ `timer_create()`, `timer_delete()` - POSIX timers
- ❌ `timer_settime()`, `timer_gettime()` - Timer operations

### 1.7 Memory Management (Currently: 10% complete)

#### Existing (Unix V6)
- ✅ `brk()`, `sbrk()` - Change data segment size (as `break()`)

#### Missing (POSIX Required)
- ❌ `mmap()` - Map files/memory
- ❌ `munmap()` - Unmap memory
- ❌ `mprotect()` - Set memory protection
- ❌ `msync()` - Synchronize memory
- ❌ `mlock()`, `munlock()` - Lock memory
- ❌ `mlockall()`, `munlockall()` - Lock all memory

## Phase 2: POSIX.2 Shell & Utilities (Priority: HIGH)

### 2.1 Required Utilities

- ❌ Standard shell (`sh`) with full POSIX features
- ❌ `awk` - Pattern scanning
- ❌ `sed` - Stream editor
- ❌ `grep` - Pattern matching
- ❌ `find` - Search files
- ❌ `sort`, `uniq` - Text processing
- ❌ `tr`, `cut`, `paste` - Text manipulation
- ❌ `test`, `[` - Condition testing
- ❌ `env` - Environment manipulation
- ❌ `make` - Build automation

### 2.2 Shell Features

- ❌ Command substitution
- ❌ Parameter expansion
- ❌ Arithmetic expansion
- ❌ Here documents
- ❌ Job control
- ❌ Functions
- ❌ Proper redirection (>, <, >>, 2>&1, etc.)
- ❌ Pipelines
- ❌ Background execution (&)

## Phase 3: Advanced POSIX Features (Priority: MEDIUM)

### 3.1 IPC (Inter-Process Communication)

- ❌ POSIX Message Queues (`mq_*`)
- ❌ POSIX Semaphores (`sem_*`)
- ❌ POSIX Shared Memory (`shm_*`)

### 3.2 Networking (POSIX Sockets)

- ❌ `socket()` - Create socket
- ❌ `bind()`, `listen()`, `accept()` - Server operations
- ❌ `connect()` - Client connection
- ❌ `send()`, `recv()` - Data transfer
- ❌ `sendto()`, `recvfrom()` - Datagram operations
- ❌ `getsockopt()`, `setsockopt()` - Socket options
- ❌ `select()`, `poll()` - I/O multiplexing

### 3.3 User/Group Database

- ❌ `getpwnam()`, `getpwuid()` - Password database
- ❌ `getgrnam()`, `getgrgid()` - Group database
- ❌ `endpwent()`, `endgrent()` - Database iteration

## Phase 4: POSIX Threads (Priority: LOW)

### 4.1 Thread Management

- ❌ `pthread_create()` - Create thread
- ❌ `pthread_join()` - Wait for thread
- ❌ `pthread_exit()` - Exit thread
- ❌ `pthread_self()` - Get thread ID
- ❌ `pthread_equal()` - Compare thread IDs
- ❌ `pthread_detach()` - Detach thread

### 4.2 Thread Synchronization

- ❌ Mutexes (`pthread_mutex_*`)
- ❌ Condition variables (`pthread_cond_*`)
- ❌ Read-write locks (`pthread_rwlock_*`)
- ❌ Barriers (`pthread_barrier_*`)

## Implementation Priority List

### Immediate (Week 1-4)
1. **`waitpid()`** - Critical for shell job control
2. **`fcntl()`** - File descriptor flags (F_GETFD, F_SETFD, F_GETFL, F_SETFL)
3. **`dup2()`** - Shell redirection
4. **`sigaction()`** - Modern signal handling
5. **Directory operations** - `opendir()`, `readdir()`, `closedir()`

### Short-term (Month 2-3)
6. **Process groups** - `setsid()`, `setpgid()`, `getpgid()`
7. **Terminal control** - `tcgetattr()`, `tcsetattr()` (termios)
8. **`getcwd()`** - Get current directory
9. **`mkdir()`, `rmdir()`** - Directory management
10. **Signal masking** - `sigprocmask()`, `sigsuspend()`

### Medium-term (Month 4-6)
11. **File metadata** - `access()`, `umask()`, `utime()`
12. **Symbolic links** - `symlink()`, `readlink()`
13. **Advanced I/O** - `select()`, `poll()`
14. **Memory mapping** - `mmap()`, `munmap()` (basic)
15. **User/group database** - `getpwnam()`, `getgrnam()`

### Long-term (Month 7-12)
16. **POSIX IPC** - Message queues, semaphores, shared memory
17. **Network sockets** - Basic TCP/UDP support
18. **POSIX timers** - High-resolution timing
19. **Thread support** - Basic pthreads
20. **Advanced shell** - Full POSIX sh compliance

## Testing Strategy

### 1. Unit Tests
- Test each system call individually
- Verify POSIX semantics (errno values, edge cases)
- Use existing POSIX test suites (like POSIX Test Suite)

### 2. Integration Tests
- Test common POSIX patterns (fork-exec, pipe-fork-exec)
- Port existing POSIX applications (busybox, dash)
- Run POSIX conformance tests

### 3. Compliance Tools
- **POSIX Test Suite** - IEEE official tests
- **LSB (Linux Standard Base)** - Application Binary Interface
- **Austin Group test suite** - POSIX compliance verification

## C Library Requirements

Many POSIX features require userspace library support:

### Must Implement in libc
- Standard I/O (stdio.h): `fopen()`, `fread()`, `fprintf()`, etc.
- String operations (string.h): `strcpy()`, `strlen()`, `strcmp()`, etc.
- Memory operations (stdlib.h): `malloc()`, `free()`, `atoi()`, etc.
- Math library (math.h): Basic functions
- Error handling: `errno`, `strerror()`, `perror()`

### Directory in `/workspaces/unix-v6/lib/libc/`
```
libc/
├── stdio/       # Standard I/O
├── stdlib/      # Standard library
├── string/      # String operations
├── unistd/      # POSIX syscall wrappers
├── signal/      # Signal handling
├── time/        # Time functions
├── pwd/         # Password database
├── grp/         # Group database
└── termios/     # Terminal I/O
```

## Header Files Required

### POSIX Headers to Create/Update
- `<unistd.h>` - POSIX operating system API
- `<fcntl.h>` - File control
- `<signal.h>` - Signals (POSIX version)
- `<sys/wait.h>` - Process wait
- `<sys/stat.h>` - File status
- `<sys/types.h>` - System types
- `<dirent.h>` - Directory entries
- `<termios.h>` - Terminal I/O
- `<pwd.h>` - Password database
- `<grp.h>` - Group database
- `<sys/time.h>` - Time structures
- `<sys/resource.h>` - Resource limits
- `<sys/mman.h>` - Memory management
- `<sys/socket.h>` - Sockets
- `<netinet/in.h>` - Internet protocols
- `<pthread.h>` - Threads

## Kernel Modifications Required

### 1. System Call Table Extension
- Expand from ~42 V6 calls to ~200+ POSIX calls
- Add system call numbers and handlers

### 2. Process Structure Updates
- Add process groups and session IDs
- Add signal masks and pending signal sets
- Add file descriptor flags (close-on-exec)
- Add resource limits

### 3. File System Enhancements
- Add symbolic link support
- Implement directory streams
- Add file locking mechanisms
- Support `fcntl()` operations

### 4. Signal System Overhaul
- Implement full POSIX signal semantics
- Add signal queuing
- Support real-time signals (optional)

### 5. Terminal Driver Updates
- Implement termios structure
- Add canonical/non-canonical modes
- Support job control signals

## Documentation Requirements

Each implemented feature must include:
1. **Man pages** (sections 2 and 3)
2. **API documentation** with examples
3. **Test cases** with expected results
4. **POSIX compliance notes** (deviations, limitations)

## Success Criteria

### Phase 1 Complete When:
- ✅ Can compile and run basic POSIX programs (bash, coreutils)
- ✅ 80%+ of POSIX.1 system calls implemented
- ✅ Pass 50%+ of POSIX Test Suite
- ✅ Can run scripts with fork, exec, wait, signals
- ✅ Full directory operations working

### Phase 2 Complete When:
- ✅ POSIX shell (dash/ash) runs correctly
- ✅ Standard utilities (grep, sed, awk) work
- ✅ Shell scripts execute properly

### Phase 3 Complete When:
- ✅ IPC mechanisms functional
- ✅ Basic networking works
- ✅ 90%+ POSIX Test Suite pass rate

### Phase 4 Complete When:
- ✅ Multi-threaded applications run
- ✅ Full POSIX.1c compliance

## Resources & References

### Standards Documents
- IEEE Std 1003.1-2001 (POSIX.1)
- IEEE Std 1003.2-1992 (POSIX.2)
- Single UNIX Specification (SUSv3)

### Reference Implementations
- **xv6** - MIT's teaching OS (modernized Unix V6)
- **Linux** - Full POSIX implementation
- **FreeBSD** - BSD POSIX implementation
- **Minix 3** - Microkernel POSIX system

### Books
- "The Design and Implementation of the FreeBSD Operating System"
- "Linux System Programming" by Robert Love
- "Advanced Programming in the UNIX Environment" (Stevens)

## Conclusion

Full POSIX support is achievable but requires systematic implementation over 6-12 months. Starting with Phase 1 critical system calls will provide immediate benefits and allow running standard Unix utilities. Each phase builds on the previous, creating a progressively more capable POSIX-compliant operating system.

**Recommended Starting Point**: Implement the "Immediate" priority items (waitpid, fcntl, dup2, sigaction, directory ops) first, as these enable the most common POSIX patterns and greatly increase application compatibility.
