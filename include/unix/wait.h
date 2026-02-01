/* wait.h - POSIX Process Wait
 * Unix V6 x86 Port - POSIX Compliance Layer
 */

#ifndef _UNIX_WAIT_H
#define _UNIX_WAIT_H

#include <unix/types.h>

/* Wait options */
#define WNOHANG     0x00000001  /* Don't block if no child has exited */
#define WUNTRACED   0x00000002  /* Report status of stopped children */
#define WCONTINUED  0x00000008  /* Report continued children */

/* Status evaluation macros */
#define WIFEXITED(status)       (((status) & 0x7f) == 0)
#define WEXITSTATUS(status)     (((status) >> 8) & 0xff)
#define WIFSIGNALED(status)     (((status) & 0x7f) != 0 && ((status) & 0x7f) != 0x7f)
#define WTERMSIG(status)        ((status) & 0x7f)
#define WIFSTOPPED(status)      (((status) & 0xff) == 0x7f)
#define WSTOPSIG(status)        (((status) >> 8) & 0xff)
#define WIFCONTINUED(status)    ((status) == 0xffff)
#define WCOREDUMP(status)       ((status) & 0x80)

/* Function prototypes */
pid_t   wait(int *status);
pid_t   waitpid(pid_t pid, int *status, int options);
pid_t   wait3(int *status, int options, struct rusage *rusage);
pid_t   wait4(pid_t pid, int *status, int options, struct rusage *rusage);

#endif /* _UNIX_WAIT_H */
