/* unistd.h - POSIX Operating System API
 * Unix V6 x86 Port - POSIX Compliance Layer
 */

#ifndef _UNIX_UNISTD_H
#define _UNIX_UNISTD_H

#include <unix/types.h>

/* Standard file descriptors */
#define STDIN_FILENO    0
#define STDOUT_FILENO   1
#define STDERR_FILENO   2

/* File access modes for access() */
#define F_OK    0       /* Test for existence */
#define X_OK    1       /* Test for execute permission */
#define W_OK    2       /* Test for write permission */
#define R_OK    4       /* Test for read permission */

/* lseek() whence values */
#define SEEK_SET    0   /* Seek from beginning */
#define SEEK_CUR    1   /* Seek from current position */
#define SEEK_END    2   /* Seek from end */

/* pathconf() / fpathconf() names */
#define _PC_LINK_MAX            0
#define _PC_MAX_CANON           1
#define _PC_MAX_INPUT           2
#define _PC_NAME_MAX            3
#define _PC_PATH_MAX            4
#define _PC_PIPE_BUF            5
#define _PC_CHOWN_RESTRICTED    6
#define _PC_NO_TRUNC            7
#define _PC_VDISABLE            8

/* sysconf() names */
#define _SC_ARG_MAX             0
#define _SC_CHILD_MAX           1
#define _SC_CLK_TCK             2
#define _SC_NGROUPS_MAX         3
#define _SC_OPEN_MAX            4
#define _SC_JOB_CONTROL         5
#define _SC_SAVED_IDS           6
#define _SC_VERSION             7
#define _SC_PAGESIZE            8
#define _SC_PAGE_SIZE           _SC_PAGESIZE

/* POSIX version */
#define _POSIX_VERSION  199009L  /* POSIX.1-1990 */

/* Process management */
pid_t   fork(void);
pid_t   getpid(void);
pid_t   getppid(void);
pid_t   getpgrp(void);
pid_t   getpgid(pid_t pid);
int     setpgid(pid_t pid, pid_t pgid);
pid_t   setsid(void);
uid_t   getuid(void);
uid_t   geteuid(void);
gid_t   getgid(void);
gid_t   getegid(void);
int     setuid(uid_t uid);
int     seteuid(uid_t uid);
int     setgid(gid_t gid);
int     setegid(gid_t gid);
int     getgroups(int size, gid_t list[]);
int     setgroups(int size, const gid_t *list);
void    _exit(int status);
int     execl(const char *path, const char *arg, ...);
int     execv(const char *path, char *const argv[]);
int     execle(const char *path, const char *arg, ...);
int     execve(const char *path, char *const argv[], char *const envp[]);
int     execlp(const char *file, const char *arg, ...);
int     execvp(const char *file, char *const argv[]);
unsigned int alarm(unsigned int seconds);
unsigned int sleep(unsigned int seconds);
int     pause(void);

/* File operations */
int     open(const char *path, int oflag, ...);
int     creat(const char *path, mode_t mode);
int     close(int fd);
ssize_t read(int fd, void *buf, size_t nbyte);
ssize_t write(int fd, const void *buf, size_t nbyte);
off_t   lseek(int fd, off_t offset, int whence);
int     dup(int fd);
int     dup2(int fd, int fd2);
int     pipe(int pipefd[2]);
int     link(const char *path1, const char *path2);
int     unlink(const char *path);
int     symlink(const char *path1, const char *path2);
ssize_t readlink(const char *path, char *buf, size_t bufsize);
int     rename(const char *old, const char *new);
int     chown(const char *path, uid_t owner, gid_t group);
int     fchown(int fd, uid_t owner, gid_t group);
int     chmod(const char *path, mode_t mode);
int     fchmod(int fd, mode_t mode);
int     access(const char *path, int amode);
mode_t  umask(mode_t cmask);
int     chdir(const char *path);
int     fchdir(int fd);
char   *getcwd(char *buf, size_t size);
int     chroot(const char *path);
int     mkdir(const char *path, mode_t mode);
int     rmdir(const char *path);
int     fsync(int fd);
int     fdatasync(int fd);
int     truncate(const char *path, off_t length);
int     ftruncate(int fd, off_t length);
int     isatty(int fd);
char   *ttyname(int fd);
int     ttyname_r(int fd, char *buf, size_t buflen);

/* Configuration */
long    pathconf(const char *path, int name);
long    fpathconf(int fd, int name);
long    sysconf(int name);

/* Misc */
int     sync(void);

#endif /* _UNIX_UNISTD_H */
