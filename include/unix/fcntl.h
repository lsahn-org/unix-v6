/* fcntl.h - POSIX File Control
 * Unix V6 x86 Port - POSIX Compliance Layer
 */

#ifndef _UNIX_FCNTL_H
#define _UNIX_FCNTL_H

#include <unix/types.h>

/* File access modes (for open) */
#define O_RDONLY    0x0000      /* Open for reading only */
#define O_WRONLY    0x0001      /* Open for writing only */
#define O_RDWR      0x0002      /* Open for reading and writing */
#define O_ACCMODE   0x0003      /* Mask for file access modes */

/* File status flags (for open) */
#define O_CREAT     0x0100      /* Create file if it doesn't exist */
#define O_EXCL      0x0200      /* Exclusive use flag */
#define O_NOCTTY    0x0400      /* Don't assign controlling terminal */
#define O_TRUNC     0x0800      /* Truncate flag */
#define O_APPEND    0x1000      /* Append mode */
#define O_NONBLOCK  0x2000      /* Non-blocking mode */
#define O_NDELAY    O_NONBLOCK  /* Same as O_NONBLOCK */
#define O_SYNC      0x4000      /* Synchronous writes */

/* fcntl() commands */
#define F_DUPFD     0           /* Duplicate file descriptor */
#define F_GETFD     1           /* Get file descriptor flags */
#define F_SETFD     2           /* Set file descriptor flags */
#define F_GETFL     3           /* Get file status flags */
#define F_SETFL     4           /* Set file status flags */
#define F_GETLK     5           /* Get record locking information */
#define F_SETLK     6           /* Set record locking information */
#define F_SETLKW    7           /* Set record locking info; wait if blocked */
#define F_GETOWN    8           /* Get process or process group ID for SIGIO */
#define F_SETOWN    9           /* Set process or process group ID for SIGIO */

/* File descriptor flags (F_GETFD, F_SETFD) */
#define FD_CLOEXEC  1           /* Close on exec */

/* File status flags (F_GETFL, F_SETFL) - subset of O_* flags */
/* Can be set: O_APPEND, O_NONBLOCK, O_SYNC */
/* Cannot be modified: O_RDONLY, O_WRONLY, O_RDWR, O_CREAT, O_EXCL, O_TRUNC */

/* Advisory file segment locking data type */
struct flock {
    short   l_type;     /* F_RDLCK, F_WRLCK, or F_UNLCK */
    short   l_whence;   /* SEEK_SET, SEEK_CUR, or SEEK_END */
    off_t   l_start;    /* Offset where lock begins */
    off_t   l_len;      /* Size of locked region (0 = to EOF) */
    pid_t   l_pid;      /* Process holding the lock (F_GETLK only) */
};

/* Lock types for flock structure */
#define F_RDLCK     1           /* Shared or read lock */
#define F_WRLCK     2           /* Exclusive or write lock */
#define F_UNLCK     3           /* Unlock */

/* Function prototypes */
int open(const char *path, int oflag, ...);
int creat(const char *path, mode_t mode);
int fcntl(int fd, int cmd, ...);

#endif /* _UNIX_FCNTL_H */
