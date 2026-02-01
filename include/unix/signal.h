/* signal.h - POSIX Signal Handling
 * Unix V6 x86 Port - POSIX Compliance Layer
 */

#ifndef _UNIX_SIGNAL_H
#define _UNIX_SIGNAL_H

#include <unix/types.h>

/* Signal numbers - POSIX required */
#define SIGHUP      1       /* Hangup */
#define SIGINT      2       /* Interrupt (Ctrl-C) */
#define SIGQUIT     3       /* Quit (Ctrl-\) */
#define SIGILL      4       /* Illegal instruction */
#define SIGTRAP     5       /* Trace trap */
#define SIGABRT     6       /* Abort */
#define SIGIOT      SIGABRT /* IOT trap (compatibility) */
#define SIGBUS      7       /* Bus error */
#define SIGFPE      8       /* Floating point exception */
#define SIGKILL     9       /* Kill (cannot be caught or ignored) */
#define SIGUSR1     10      /* User-defined signal 1 */
#define SIGSEGV     11      /* Segmentation violation */
#define SIGUSR2     12      /* User-defined signal 2 */
#define SIGPIPE     13      /* Write on a pipe with no reader */
#define SIGALRM     14      /* Alarm clock */
#define SIGTERM     15      /* Termination */
#define SIGSTKFLT   16      /* Stack fault (not POSIX) */
#define SIGCHLD     17      /* Child status changed */
#define SIGCLD      SIGCHLD /* Compatibility */
#define SIGCONT     18      /* Continue if stopped */
#define SIGSTOP     19      /* Stop (cannot be caught or ignored) */
#define SIGTSTP     20      /* Stop typed at terminal (Ctrl-Z) */
#define SIGTTIN     21      /* Background read from control terminal */
#define SIGTTOU     22      /* Background write to control terminal */
#define SIGURG      23      /* Urgent condition on socket */
#define SIGXCPU     24      /* CPU time limit exceeded */
#define SIGXFSZ     25      /* File size limit exceeded */
#define SIGVTALRM   26      /* Virtual timer expired */
#define SIGPROF     27      /* Profiling timer expired */
#define SIGWINCH    28      /* Window size change */
#define SIGIO       29      /* I/O now possible */
#define SIGPOLL     SIGIO   /* Compatibility */
#define SIGPWR      30      /* Power failure */
#define SIGSYS      31      /* Bad system call */

#define _NSIG       32      /* Number of signals */

/* Special signal handler values */
typedef void (*sighandler_t)(int);

#define SIG_DFL     ((sighandler_t)0)  /* Default action */
#define SIG_IGN     ((sighandler_t)1)  /* Ignore signal */
#define SIG_ERR     ((sighandler_t)-1) /* Error return */

/* Signal set type */
typedef struct {
    unsigned long sig[2];   /* Bit mask for signals 0-63 */
} sigset_t;

/* sigaction() flags */
#define SA_NOCLDSTOP    0x00000001  /* Don't generate SIGCHLD when children stop */
#define SA_NOCLDWAIT    0x00000002  /* Don't create zombie on child death */
#define SA_SIGINFO      0x00000004  /* Use sa_sigaction instead of sa_handler */
#define SA_RESTART      0x10000000  /* Restart syscall on signal return */
#define SA_NODEFER      0x40000000  /* Don't mask this signal */
#define SA_RESETHAND    0x80000000  /* Reset to SIG_DFL on entry */
#define SA_NOMASK       SA_NODEFER  /* Compatibility */
#define SA_ONESHOT      SA_RESETHAND /* Compatibility */

/* Signal information structure (for SA_SIGINFO) */
typedef struct {
    int     si_signo;   /* Signal number */
    int     si_code;    /* Signal code */
    int     si_errno;   /* Error number */
    pid_t   si_pid;     /* Sending process ID */
    uid_t   si_uid;     /* Sending process real UID */
    int     si_status;  /* Exit value or signal */
    void    *si_addr;   /* Faulting address */
    long    si_band;    /* Band event for SIGPOLL */
    int     si_fd;      /* File descriptor */
} siginfo_t;

/* Signal action structure */
struct sigaction {
    union {
        sighandler_t sa_handler;        /* Signal handler */
        void (*sa_sigaction)(int, siginfo_t *, void *); /* Extended handler */
    };
    sigset_t    sa_mask;                /* Signals to block */
    int         sa_flags;               /* Special flags */
};

/* sigprocmask() how parameter */
#define SIG_BLOCK       0   /* Block signals */
#define SIG_UNBLOCK     1   /* Unblock signals */
#define SIG_SETMASK     2   /* Set signal mask */

/* Signal stack structure */
typedef struct {
    void    *ss_sp;     /* Stack base or pointer */
    int     ss_flags;   /* Flags */
    size_t  ss_size;    /* Stack size */
} stack_t;

/* sigaltstack() flags */
#define SS_ONSTACK      0x0001  /* Process is executing on alternate stack */
#define SS_DISABLE      0x0002  /* Disable alternate stack */
#define MINSIGSTKSZ     2048    /* Minimum stack size */
#define SIGSTKSZ        8192    /* Recommended stack size */

/* Function prototypes */
int         kill(pid_t pid, int sig);
int         raise(int sig);
int         sigaction(int sig, const struct sigaction *act, struct sigaction *oldact);
int         sigprocmask(int how, const sigset_t *set, sigset_t *oldset);
int         sigpending(sigset_t *set);
int         sigsuspend(const sigset_t *mask);
sighandler_t signal(int sig, sighandler_t handler);  /* Deprecated, use sigaction */

/* Signal set operations */
int         sigemptyset(sigset_t *set);
int         sigfillset(sigset_t *set);
int         sigaddset(sigset_t *set, int signo);
int         sigdelset(sigset_t *set, int signo);
int         sigismember(const sigset_t *set, int signo);

/* Alternate signal stack */
int         sigaltstack(const stack_t *ss, stack_t *oss);

#endif /* _UNIX_SIGNAL_H */
