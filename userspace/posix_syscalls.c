/* posix_syscalls.c - POSIX System Call Wrappers
 * Unix V6 x86 Port - Userspace Library
 *
 * This file provides userspace wrappers for POSIX system calls
 */

#include "syscalls.h"

/* System call numbers - POSIX extensions */
#define SYS_waitpid         64
#define SYS_getppid         65
#define SYS_getpgrp         66
#define SYS_setpgid         67
#define SYS_setsid          68
#define SYS_geteuid         69
#define SYS_getegid         70
#define SYS_dup2            71
#define SYS_fcntl           72
#define SYS_access          73
#define SYS_umask           74
#define SYS_mkdir           75
#define SYS_rmdir           76
#define SYS_getcwd          77
#define SYS_pause           78
#define SYS_alarm           79
#define SYS_opendir         80
#define SYS_readdir         81
#define SYS_closedir        82
#define SYS_rewinddir       83
#define SYS_sigemptyset     84
#define SYS_sigfillset      85
#define SYS_sigaddset       86
#define SYS_sigdelset       87
#define SYS_sigismember     88
#define SYS_sigaction       89
#define SYS_sigprocmask     90
#define SYS_sigpending      91
#define SYS_sigsuspend      92
#define SYS_raise           93

/* System call wrapper macro */
#define SYSCALL(name, num, ...) \
    __asm__ volatile ( \
        "int $0x80" \
        : "=a" (ret) \
        : "a" (num), ##__VA_ARGS__ \
        : "memory" \
    )

/*
 * waitpid - Wait for specific child process
 */
int waitpid(int pid, int *status, int options) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_waitpid), "b" (pid), "c" (status), "d" (options)
        : "memory"
    );
    if (ret < 0) {
        errno = -ret;
        return -1;
    }
    return ret;
}

/*
 * getppid - Get parent process ID
 */
int getppid(void) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_getppid)
        : "memory"
    );
    return ret;
}

/*
 * getpgrp - Get process group ID
 */
int getpgrp(void) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_getpgrp)
        : "memory"
    );
    return ret;
}

/*
 * setpgid - Set process group ID
 */
int setpgid(int pid, int pgid) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_setpgid), "b" (pid), "c" (pgid)
        : "memory"
    );
    if (ret < 0) {
        errno = -ret;
        return -1;
    }
    return ret;
}

/*
 * setsid - Create new session
 */
int setsid(void) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_setsid)
        : "memory"
    );
    if (ret < 0) {
        errno = -ret;
        return -1;
    }
    return ret;
}

/*
 * geteuid - Get effective user ID
 */
int geteuid(void) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_geteuid)
        : "memory"
    );
    return ret;
}

/*
 * getegid - Get effective group ID
 */
int getegid(void) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_getegid)
        : "memory"
    );
    return ret;
}

/*
 * dup2 - Duplicate file descriptor to specific FD
 */
int dup2(int oldfd, int newfd) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_dup2), "b" (oldfd), "c" (newfd)
        : "memory"
    );
    if (ret < 0) {
        errno = -ret;
        return -1;
    }
    return ret;
}

/*
 * fcntl - File control operations
 */
int fcntl(int fd, int cmd, ...) {
    int ret;
    int arg = 0;  /* Simplified - should handle va_args properly */
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_fcntl), "b" (fd), "c" (cmd), "d" (arg)
        : "memory"
    );
    if (ret < 0) {
        errno = -ret;
        return -1;
    }
    return ret;
}

/*
 * access - Check file accessibility
 */
int access(const char *pathname, int mode) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_access), "b" (pathname), "c" (mode)
        : "memory"
    );
    if (ret < 0) {
        errno = -ret;
        return -1;
    }
    return ret;
}

/*
 * umask - Set file creation mode mask
 */
int umask(int mask) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_umask), "b" (mask)
        : "memory"
    );
    return ret;
}

/*
 * mkdir - Create directory
 */
int mkdir(const char *pathname, int mode) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_mkdir), "b" (pathname), "c" (mode)
        : "memory"
    );
    if (ret < 0) {
        errno = -ret;
        return -1;
    }
    return ret;
}

/*
 * rmdir - Remove directory
 */
int rmdir(const char *pathname) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_rmdir), "b" (pathname)
        : "memory"
    );
    if (ret < 0) {
        errno = -ret;
        return -1;
    }
    return ret;
}

/*
 * getcwd - Get current working directory
 */
char *getcwd(char *buf, int size) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_getcwd), "b" (buf), "c" (size)
        : "memory"
    );
    if (ret < 0) {
        errno = -ret;
        return (char *)0;
    }
    return (char *)ret;
}

/*
 * pause - Wait for signal
 */
int pause(void) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_pause)
        : "memory"
    );
    errno = -ret;
    return -1;
}

/*
 * alarm - Schedule alarm signal
 */
unsigned int alarm(unsigned int seconds) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_alarm), "b" (seconds)
        : "memory"
    );
    return (unsigned int)ret;
}

/*
 * raise - Send signal to self
 */
int raise(int sig) {
    int ret;
    __asm__ volatile (
        "int $0x80"
        : "=a" (ret)
        : "a" (SYS_raise), "b" (sig)
        : "memory"
    );
    if (ret < 0) {
        errno = -ret;
        return -1;
    }
    return ret;
}
