/* fcntl.c - POSIX File Control Operations
 * Unix V6 x86 Port - File Descriptor and File Control
 *
 * Implements fcntl() for file descriptor manipulation,
 * file status flags, and advisory record locking
 */

#include "include/param.h"
#include "include/types.h"
#include "include/systm.h"
#include "include/user.h"
#include "include/file.h"
#include "include/inode.h"

/* File descriptor flags (for F_GETFD/F_SETFD) */
#define FD_CLOEXEC      1       /* Close on exec */

/* File status flags (for F_GETFL/F_SETFL) */
#define O_APPEND        02000   /* Append mode */
#define O_NONBLOCK      04000   /* Non-blocking I/O */
#define O_ASYNC         020000  /* Asynchronous I/O */

/* File locking (for F_GETLK/F_SETLK/F_SETLKW) */
#define F_RDLCK         0       /* Read lock */
#define F_WRLCK         1       /* Write lock */
#define F_UNLCK         2       /* Unlock */

/* flock structure for record locking */
struct flock {
    short l_type;       /* Lock type: F_RDLCK, F_WRLCK, F_UNLCK */
    short l_whence;     /* SEEK_SET, SEEK_CUR, SEEK_END */
    off_t l_start;      /* Starting offset */
    off_t l_len;        /* Length of region */
    pid_t l_pid;        /* PID of process holding lock (F_GETLK) */
};

/*
 * sys_fcntl - File control operations
 *
 * Commands:
 *  F_DUPFD - Duplicate file descriptor
 *  F_GETFD - Get file descriptor flags
 *  F_SETFD - Set file descriptor flags
 *  F_GETFL - Get file status flags
 *  F_SETFL - Set file status flags
 *  F_GETLK - Get file lock information
 *  F_SETLK - Set file lock (non-blocking)
 *  F_SETLKW - Set file lock (blocking)
 */
int sys_fcntl(void) {
    int fd, cmd;
    int arg;
    struct file *fp;
    int i;
    
    fd = u.u_arg[0];
    cmd = u.u_arg[1];
    arg = u.u_arg[2];
    
    /* Validate file descriptor */
    if (fd < 0 || fd >= NOFILE) {
        u.u_error = EBADF;
        return -1;
    }
    
    fp = u.u_ofile[fd];
    if (fp == 0) {
        u.u_error = EBADF;
        return -1;
    }
    
    switch (cmd) {
    
    case 0:  /* F_DUPFD - Duplicate file descriptor */
        /* Find first available FD >= arg */
        for (i = arg; i < NOFILE; i++) {
            if (u.u_ofile[i] == 0) {
                /* Found free descriptor */
                u.u_ofile[i] = fp;
                fp->f_count++;
                u.u_rval = i;
                return 0;
            }
        }
        u.u_error = EMFILE;  /* Too many open files */
        return -1;
    
    case 1:  /* F_GETFD - Get file descriptor flags */
        /* Return close-on-exec flag (not yet implemented) */
        u.u_rval = 0;
        return 0;
    
    case 2:  /* F_SETFD - Set file descriptor flags */
        /* Set close-on-exec flag (not yet implemented) */
        /* arg: 1 = set FD_CLOEXEC, 0 = clear */
        return 0;
    
    case 3:  /* F_GETFL - Get file status flags */
        /* Return open mode flags */
        u.u_rval = fp->f_flag & (FREAD | FWRITE | O_APPEND | O_NONBLOCK | O_ASYNC);
        return 0;
    
    case 4:  /* F_SETFL - Set file status flags */
        /* Set append and non-blocking flags */
        if (arg & O_APPEND) {
            fp->f_flag |= O_APPEND;
        } else {
            fp->f_flag &= ~O_APPEND;
        }
        if (arg & O_NONBLOCK) {
            fp->f_flag |= O_NONBLOCK;
        } else {
            fp->f_flag &= ~O_NONBLOCK;
        }
        return 0;
    
    case 5:  /* F_GETLK - Get file lock */
        /* Simplified: just return unlock (no locks held) */
        {
            struct flock *lp = (struct flock *)arg;
            lp->l_type = F_UNLCK;
            lp->l_pid = 0;
        }
        return 0;
    
    case 6:  /* F_SETLK - Set file lock (non-blocking) */
        /* Advisory locking - simplified implementation */
        /* In a real system, would track locks per inode */
        {
            struct flock *lp = (struct flock *)arg;
            if (lp->l_type == F_UNLCK) {
                /* Unlock - always succeeds */
                return 0;
            }
            /* Lock - always succeeds (no contention checking) */
            return 0;
        }
    
    case 7:  /* F_SETLKW - Set file lock (blocking) */
        /* Same as F_SETLK but blocks if lock unavailable */
        /* Simplified to just succeed immediately */
        {
            struct flock *lp = (struct flock *)arg;
            if (lp->l_type == F_UNLCK) {
                return 0;
            }
            return 0;
        }
    
    default:
        u.u_error = EINVAL;
        return -1;
    }
    
    return 0;
}

/*
 * sys_dup - Duplicate file descriptor
 * Already exists in sys.c but fcntl F_DUPFD is more powerful
 */

/*
 * sys_dup2 - Duplicate to specific descriptor
 * Already implemented in posix.c
 */

/*
 * File locking helper functions (simplified)
 */

/*
 * Check if a file region is locked
 * Returns: 0 if unlocked, 1 if locked
 */
int is_locked(struct inode *ip, off_t start, off_t len, int type) {
    /* Simplified - no actual locking yet */
    return 0;
}

/*
 * Acquire a file lock
 * Returns: 0 on success, -1 on failure
 */
int acquire_lock(struct inode *ip, off_t start, off_t len, int type) {
    /* Simplified - always succeeds */
    return 0;
}

/*
 * Release a file lock
 * Returns: 0 on success, -1 on failure
 */
int release_lock(struct inode *ip, off_t start, off_t len) {
    /* Simplified - always succeeds */
    return 0;
}
