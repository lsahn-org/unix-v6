/* syscalls.c */

/* Syscall numbers */
#define SYS_EXIT    1
#define SYS_FORK    2
#define SYS_READ    3
#define SYS_WRITE   4
#define SYS_OPEN    5
#define SYS_CLOSE   6
#define SYS_WAIT    7
#define SYS_EXEC    11
#define SYS_CHDIR   12
#define SYS_GETPID  20
#define SYS_SETUID  23
#define SYS_GETUID  24
#define SYS_SETGID  46
#define SYS_GETGID  47

/* POSIX syscall numbers */
#define SYS_WAITPID 64
#define SYS_GETPPID 65
#define SYS_GETPGRP 66
#define SYS_SETPGID 67
#define SYS_SETSID  68
#define SYS_GETEUID 69
#define SYS_GETEGID 70
#define SYS_DUP2    71
#define SYS_MKDIR   75
#define SYS_RMDIR   76
#define SYS_GETCWD  77
#define SYS_ALARM   78
#define SYS_PAUSE   79

int errno;

static long syscall0(long num) {
    long ret;
    unsigned char err;
    asm volatile ("int $0x80; setc %1"
                  : "=a" (ret), "=q" (err)
                  : "0" (num)
                  : "cc", "memory");
    if (err) {
        errno = (int)ret;
        return -1;
    }
    return ret;
}

static long syscall1(long num, long a1) {
    long ret;
    unsigned char err;
    asm volatile ("int $0x80; setc %1"
                  : "=a" (ret), "=q" (err)
                  : "0" (num), "b" (a1)
                  : "cc", "memory");
    if (err) {
        errno = (int)ret;
        return -1;
    }
    return ret;
}

static long syscall2(long num, long a1, long a2) {
    long ret;
    unsigned char err;
    asm volatile ("int $0x80; setc %1"
                  : "=a" (ret), "=q" (err)
                  : "0" (num), "b" (a1), "c" (a2)
                  : "cc", "memory");
    if (err) {
        errno = (int)ret;
        return -1;
    }
    return ret;
}

static long syscall3(long num, long a1, long a2, long a3) {
    long ret;
    unsigned char err;
    asm volatile ("int $0x80; setc %1"
                  : "=a" (ret), "=q" (err)
                  : "0" (num), "b" (a1), "c" (a2), "d" (a3)
                  : "cc", "memory");
    if (err) {
        errno = (int)ret;
        return -1;
    }
    return ret;
}

int fork(void) {
    return (int)syscall0(SYS_FORK);
}

int exec(const char *filename, char *const argv[]) {
    return (int)syscall2(SYS_EXEC, (long)filename, (long)argv);
}

void exit(int status) {
    (void)syscall1(SYS_EXIT, status);
    while(1);
}

int wait(int *status) {
    long ret;
    long st;
    unsigned char err;
    asm volatile ("int $0x80; setc %2"
                  : "=a" (ret), "=c" (st), "=q" (err)
                  : "0" (SYS_WAIT)
                  : "cc", "memory");
    if (err) {
        errno = (int)ret;
        return -1;
    }
    if (status) {
        *status = (int)st;
    }
    return (int)ret;
}

int write(int fd, const void *buf, int count) {
    return (int)syscall3(SYS_WRITE, fd, (long)buf, count);
}

int read(int fd, void *buf, int count) {
    return (int)syscall3(SYS_READ, fd, (long)buf, count);
}

int open(const char *path, int mode) {
    return (int)syscall2(SYS_OPEN, (long)path, mode);
}

int close(int fd) {
    return (int)syscall1(SYS_CLOSE, fd);
}

int chdir(const char *path) {
    return (int)syscall1(SYS_CHDIR, (long)path);
}

int getpid(void) {
    return (int)syscall0(SYS_GETPID);
}

int getuid(void) {
    return (int)syscall0(SYS_GETUID);
}

int getgid(void) {
    return (int)syscall0(SYS_GETGID);
}

int setuid(int uid) {
    return (int)syscall1(SYS_SETUID, uid);
}

int setgid(int gid) {
    return (int)syscall1(SYS_SETGID, gid);
}

/* POSIX syscall wrappers */

int waitpid(int pid, int *status, int options) {
    long ret;
    long st;
    unsigned char err;
    asm volatile ("int $0x80; setc %2"
                  : "=a" (ret), "=c" (st), "=q" (err)
                  : "0" (SYS_WAITPID), "b" (pid), "d" (options)
                  : "cc", "memory");
    if (err) {
        errno = (int)ret;
        return -1;
    }
    if (status) {
        *status = (int)st;
    }
    return (int)ret;
}

int getppid(void) {
    return (int)syscall0(SYS_GETPPID);
}

int getpgrp(void) {
    return (int)syscall0(SYS_GETPGRP);
}

int setpgid(int pid, int pgid) {
    return (int)syscall2(SYS_SETPGID, pid, pgid);
}

int setsid(void) {
    return (int)syscall0(SYS_SETSID);
}

int geteuid(void) {
    return (int)syscall0(SYS_GETEUID);
}

int getegid(void) {
    return (int)syscall0(SYS_GETEGID);
}

int dup2(int oldfd, int newfd) {
    return (int)syscall2(SYS_DUP2, oldfd, newfd);
}

int mkdir(const char *pathname, int mode) {
    return (int)syscall2(SYS_MKDIR, (long)pathname, mode);
}

int rmdir(const char *pathname) {
    return (int)syscall1(SYS_RMDIR, (long)pathname);
}

char *getcwd(char *buf, int size) {
    long ret;
    unsigned char err;
    asm volatile ("int $0x80; setc %1"
                  : "=a" (ret), "=q" (err)
                  : "0" (SYS_GETCWD), "b" (buf), "c" (size)
                  : "cc", "memory");
    if (err) {
        errno = (int)ret;
        return 0;
    }
    return (char *)ret;
}

unsigned int alarm(unsigned int seconds) {
    return (unsigned int)syscall1(SYS_ALARM, seconds);
}

int pause(void) {
    return (int)syscall0(SYS_PAUSE);
}
