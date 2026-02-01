/* sysent.c - Unix V6 x86 Port System Call Table
 * Ported from original V6 ken/sysent.c for PDP-11
 * Switch table for processing system calls
 *
 * Original authors: Ken Thompson, Dennis Ritchie
 * x86 port: Unix V6 Modernization Project
 */

#include "include/types.h"
#include "include/param.h"
#include "include/systm.h"
#include "include/user.h"

/* Forward declarations for system call handlers */
/* These are implemented in sys.c and sig.c */
int nullsys(void);
int nosys(void);
int rexit(void);
int fork(void);
int sysread(void);
int syswrite(void);
int sysopen(void);
int sysclose(void);
int syswait(void);
int creat(void);
int link(void);
int unlink(void);
int exec(void);
int chdir(void);
int gtime(void);
int mknod(void);
int chmod(void);
int chown(void);
int sbreak(void);
int stat(void);
int seek(void);
int getpid(void);
int smount(void);
int sumount(void);
int setuid(void);
int getuid(void);
int stime(void);
int ptrace(void);
int fstat(void);
int stty(void);
int gtty(void);
int nice(void);
int sslep(void);
int sync(void);
int kill(void);
int getswit(void);
int dup(void);
int syspipe(void);
int times(void);
int profil(void);
int setgid(void);
int getgid(void);
int ssig(void);

/* POSIX extensions */
int sys_waitpid(void);
int sys_getppid(void);
int sys_getpgrp(void);
int sys_setpgid(void);
int sys_setsid(void);
int sys_geteuid(void);
int sys_getegid(void);
int sys_dup2(void);
int sys_fcntl(void);
int sys_access(void);
int sys_umask(void);
int sys_mkdir(void);
int sys_rmdir(void);
int sys_getcwd(void);
int sys_pause(void);
int sys_alarm(void);
int sys_sleep(void);
int sys_exit(void);
int sys_symlink(void);
int sys_readlink(void);
int sys_rename(void);
int sys_opendir(void);
int sys_readdir(void);
int sys_closedir(void);
int sys_rewinddir(void);
int sys_sigemptyset(void);
int sys_sigfillset(void);
int sys_sigaddset(void);
int sys_sigdelset(void);
int sys_sigismember(void);
int sys_sigaction(void);
int sys_sigprocmask(void);
int sys_sigpending(void);
int sys_sigsuspend(void);
int sys_raise(void);
int sys_tcgetattr(void);
int sys_tcsetattr(void);
int sys_tcflush(void);
int sys_tcflow(void);
int sys_tcsendbreak(void);
int sys_cfgetispeed(void);
int sys_cfgetospeed(void);
int sys_cfsetispeed(void);
int sys_cfsetospeed(void);
int sys_select(void);
int sys_poll(void);

/*
 * System call entry table
 * Each entry contains: { nargs, handler_function }
 *
 * Based on original V6 sysent[] table
 */
struct sysent {
    int8_t  sy_narg;            /* Number of arguments */
    int     (*sy_call)(void);   /* Handler function */
};

struct sysent sysent[] = {
    { 0, nullsys },         /*  0 = indir/nosys */
    { 0, rexit },           /*  1 = exit */
    { 0, fork },            /*  2 = fork */
    { 2, sysread },         /*  3 = read */
    { 2, syswrite },        /*  4 = write */
    { 2, sysopen },         /*  5 = open */
    { 0, sysclose },        /*  6 = close */
    { 0, syswait },         /*  7 = wait */
    { 2, creat },           /*  8 = creat */
    { 2, link },            /*  9 = link */
    { 1, unlink },          /* 10 = unlink */
    { 2, exec },            /* 11 = exec */
    { 1, chdir },           /* 12 = chdir */
    { 0, gtime },           /* 13 = time */
    { 3, mknod },           /* 14 = mknod */
    { 2, chmod },           /* 15 = chmod */
    { 2, chown },           /* 16 = chown */
    { 1, sbreak },          /* 17 = break */
    { 2, stat },            /* 18 = stat */
    { 2, seek },            /* 19 = seek */
    { 0, getpid },          /* 20 = getpid */
    { 3, smount },          /* 21 = mount */
    { 1, sumount },         /* 22 = umount */
    { 0, setuid },          /* 23 = setuid */
    { 0, getuid },          /* 24 = getuid */
    { 0, stime },           /* 25 = stime */
    { 3, ptrace },          /* 26 = ptrace */
    { 0, nosys },           /* 27 = x */
    { 1, fstat },           /* 28 = fstat */
    { 0, nosys },           /* 29 = x */
    { 1, nullsys },         /* 30 = smdate (inoperative) */
    { 1, stty },            /* 31 = stty */
    { 1, gtty },            /* 32 = gtty */
    { 0, nosys },           /* 33 = x */
    { 0, nice },            /* 34 = nice */
    { 0, sslep },           /* 35 = sleep */
    { 0, sync },            /* 36 = sync */
    { 1, kill },            /* 37 = kill */
    { 0, getswit },         /* 38 = switch */
    { 0, nosys },           /* 39 = x */
    { 0, nosys },           /* 40 = x */
    { 0, dup },             /* 41 = dup */
    { 0, syspipe },         /* 42 = pipe */
    { 1, times },           /* 43 = times */
    { 4, profil },          /* 44 = prof */
    { 0, nosys },           /* 45 = tiu */
    { 0, setgid },          /* 46 = setgid */
    { 0, getgid },          /* 47 = getgid */
    { 2, ssig },            /* 48 = sig */
    { 0, nosys },           /* 49 = x */
    { 0, nosys },           /* 50 = x */
    { 0, nosys },           /* 51 = x */
    { 0, nosys },           /* 52 = x */
    { 0, nosys },           /* 53 = x */
    { 0, nosys },           /* 54 = x */
    { 0, nosys },           /* 55 = x */
    { 0, nosys },           /* 56 = x */
    { 0, nosys },           /* 57 = x */
    { 0, nosys },           /* 58 = x */
    { 0, nosys },           /* 59 = x */
    { 0, nosys },           /* 60 = x */
    { 0, nosys },           /* 61 = x */
    { 0, nosys },           /* 62 = x */
    { 0, nosys },           /* 63 = x */
    /* POSIX extensions start here */
    { 3, sys_waitpid },     /* 64 = waitpid */
    { 0, sys_getppid },     /* 65 = getppid */
    { 0, sys_getpgrp },     /* 66 = getpgrp */
    { 2, sys_setpgid },     /* 67 = setpgid */
    { 0, sys_setsid },      /* 68 = setsid */
    { 0, sys_geteuid },     /* 69 = geteuid */
    { 0, sys_getegid },     /* 70 = getegid */
    { 2, sys_dup2 },        /* 71 = dup2 */
    { 3, sys_fcntl },       /* 72 = fcntl */
    { 2, sys_access },      /* 73 = access */
    { 1, sys_umask },       /* 74 = umask */
    { 2, sys_mkdir },       /* 75 = mkdir */
    { 1, sys_rmdir },       /* 76 = rmdir */
    { 2, sys_getcwd },      /* 77 = getcwd */
    { 0, sys_pause },       /* 78 = pause */
    { 1, sys_alarm },       /* 79 = alarm */
    { 1, sys_sleep },       /* 80 = sleep */
    { 1, sys_exit },        /* 81 = _exit */
    { 2, sys_symlink },     /* 82 = symlink */
    { 2, sys_readlink },    /* 83 = readlink */
    { 2, sys_rename },      /* 84 = rename */
    { 1, sys_opendir },     /* 85 = opendir */
    { 1, sys_readdir },     /* 86 = readdir */
    { 1, sys_closedir },    /* 87 = closedir */
    { 1, sys_rewinddir },   /* 88 = rewinddir */
    { 1, sys_sigemptyset }, /* 89 = sigemptyset */
    { 1, sys_sigfillset },  /* 90 = sigfillset */
    { 2, sys_sigaddset },   /* 91 = sigaddset */
    { 2, sys_sigdelset },   /* 92 = sigdelset */
    { 2, sys_sigismember }, /* 93 = sigismember */
    { 3, sys_sigaction },   /* 94 = sigaction */
    { 3, sys_sigprocmask }, /* 95 = sigprocmask */
    { 1, sys_sigpending },  /* 96 = sigpending */
    { 1, sys_sigsuspend },  /* 97 = sigsuspend */
    { 1, sys_raise },       /* 98 = raise */
    { 2, sys_tcgetattr },   /* 99 = tcgetattr */
    { 3, sys_tcsetattr },   /* 100 = tcsetattr */
    { 2, sys_tcflush },     /* 101 = tcflush */
    { 2, sys_tcflow },      /* 102 = tcflow */
    { 2, sys_tcsendbreak }, /* 103 = tcsendbreak */
    { 1, sys_cfgetispeed }, /* 104 = cfgetispeed */
    { 1, sys_cfgetospeed }, /* 105 = cfgetospeed */
    { 2, sys_cfsetispeed }, /* 106 = cfsetispeed */
    { 2, sys_cfsetospeed }, /* 107 = cfsetospeed */
    { 5, sys_select },      /* 108 = select */
    { 3, sys_poll },        /* 109 = poll */
};

/* Number of system calls */
int nsysent = sizeof(sysent) / sizeof(struct sysent);

/*
 * nullsys - Null system call (do nothing)
 */
int nullsys(void) {
    return 0;
}

/*
 * nosys - Undefined system call
 */
int nosys(void) {
    extern struct user u;
    u.u_error = EINVAL;
    return -1;
}
