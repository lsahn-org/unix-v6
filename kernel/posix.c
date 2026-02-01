/* posix.c - POSIX System Call Implementations
 * Unix V6 x86 Port - Extended POSIX Compliance Layer
 *
 * This file contains implementations of POSIX system calls
 * that extend beyond the original Unix V6 functionality.
 */

#include "include/param.h"
#include "include/types.h"
#include "include/systm.h"
#include "include/user.h"
#include "include/proc.h"
#include "include/file.h"
#include "include/inode.h"

extern struct proc proc[];
extern struct file file[];
extern int uchar(void);
extern struct inode *maknode(int mode);

/*
 * waitpid - Wait for specific child process
 * POSIX extension to wait()
 *
 * pid > 0:  Wait for child with process ID = pid
 * pid = 0:  Wait for any child in same process group
 * pid = -1: Wait for any child (same as wait())
 * pid < -1: Wait for any child in process group = |pid|
 *
 * options: WNOHANG, WUNTRACED, WCONTINUED
 */
int sys_waitpid(void) {
    pid_t pid;
    int *status;
    int options;
    struct proc *p;
    int found, f;
    
    /* Get arguments from user space */
    pid = u.u_arg[0];
    status = (int *)u.u_arg[1];
    options = u.u_arg[2];
    
loop:
    found = 0;
    
    /* Search for child processes */
    for (p = &proc[0]; p < &proc[NPROC]; p++) {
        /* Skip if not our child */
        if (p->p_ppid != u.u_procp->p_pid)
            continue;
            
        /* Check if this process matches the wait criteria */
        if (pid > 0 && p->p_pid != pid)
            continue;
        if (pid == 0 && p->p_pgrp != u.u_procp->p_pgrp)
            continue;
        if (pid < -1 && p->p_pgrp != -pid)
            continue;
            
        found = 1;
        
        /* Check if process is a zombie */
        if (p->p_stat == SZOMB) {
            /* Return status to user */
            if (status != NULL) {
                *status = (p->p_exit << 8) | (p->p_sig & 0x7f);
            }
            
            /* Free process slot */
            f = p->p_pid;
            p->p_stat = SNULL;
            p->p_pid = 0;
            p->p_ppid = 0;
            p->p_pgrp = 0;
            p->p_sig = 0;
            
            /* Return child PID */
            u.u_rval = f;
            return 0;
        }
        
        /* Check for stopped process if WUNTRACED */
        if ((options & 0x02) && p->p_stat == SSTOP) {  /* WUNTRACED */
            if (status != NULL) {
                *status = 0x7f | (p->p_sig << 8);
            }
            u.u_rval = p->p_pid;
            return 0;
        }
    }
    
    /* No children found */
    if (!found) {
        u.u_error = ECHILD;
        return -1;
    }
    
    /* WNOHANG - return immediately if no zombie */
    if (options & 0x01) {  /* WNOHANG */
        u.u_rval = 0;
        return 0;
    }
    
    /* Sleep until a child changes state */
    sleep((caddr_t)u.u_procp, PWAIT);
    goto loop;
}

/*
 * getppid - Get parent process ID
 */
int sys_getppid(void) {
    u.u_rval = u.u_procp->p_ppid;
    return 0;
}

/*
 * getpgrp - Get process group ID
 */
int sys_getpgrp(void) {
    u.u_rval = u.u_procp->p_pgrp;
    return 0;
}

/*
 * setpgid - Set process group ID
 */
int sys_setpgid(void) {
    pid_t pid, pgid;
    struct proc *p;
    
    pid = u.u_arg[0];
    pgid = u.u_arg[1];
    
    /* If pid == 0, use current process */
    if (pid == 0)
        pid = u.u_procp->p_pid;
        
    /* If pgid == 0, use pid */
    if (pgid == 0)
        pgid = pid;
        
    /* Find the process */
    for (p = &proc[0]; p < &proc[NPROC]; p++) {
        if (p->p_pid == pid) {
            /* Can only set pgid for self or child */
            if (p->p_pid != u.u_procp->p_pid && p->p_ppid != u.u_procp->p_pid) {
                u.u_error = ESRCH;
                return -1;
            }
            
            /* Set process group */
            p->p_pgrp = pgid;
            return 0;
        }
    }
    
    u.u_error = ESRCH;
    return -1;
}

/*
 * setsid - Create new session
 */
int sys_setsid(void) {
    struct proc *p = u.u_procp;
    
    /* Can't create session if already a process group leader */
    if (p->p_pid == p->p_pgrp) {
        u.u_error = EPERM;
        return -1;
    }
    
    /* Create new session and process group */
    p->p_pgrp = p->p_pid;
    
    /* Return new session ID (which is process group ID) */
    u.u_rval = p->p_pgrp;
    return 0;
}

/*
 * geteuid - Get effective user ID
 */
int sys_geteuid(void) {
    /* For now, effective UID == real UID (no setuid support yet) */
    u.u_rval = u.u_uid;
    return 0;
}

/*
 * getegid - Get effective group ID
 */
int sys_getegid(void) {
    /* For now, effective GID == real GID */
    u.u_rval = u.u_gid;
    return 0;
}

/*
 * dup2 - Duplicate file descriptor to specific FD
 */
int sys_dup2(void) {
    int oldfd, newfd;
    struct file *fp, *newfp;
    int i;
    
    oldfd = u.u_arg[0];
    newfd = u.u_arg[1];
    
    /* Validate old FD */
    if (oldfd < 0 || oldfd >= NOFILE || (fp = u.u_ofile[oldfd]) == NULL) {
        u.u_error = EBADF;
        return -1;
    }
    
    /* Validate new FD */
    if (newfd < 0 || newfd >= NOFILE) {
        u.u_error = EBADF;
        return -1;
    }
    
    /* If same FD, just return */
    if (oldfd == newfd) {
        u.u_rval = newfd;
        return 0;
    }
    
    /* Close new FD if already open */
    if ((newfp = u.u_ofile[newfd]) != NULL) {
        u.u_ofile[newfd] = NULL;
        closef(newfp);
    }
    
    /* Duplicate the file pointer */
    u.u_ofile[newfd] = fp;
    fp->f_count++;
    
    u.u_rval = newfd;
    return 0;
}

/*
 * fcntl - File control operations
 */
int sys_fcntl(void) {
    int fd, cmd, arg;
    struct file *fp;
    int i;
    
    fd = u.u_arg[0];
    cmd = u.u_arg[1];
    arg = u.u_arg[2];
    
    /* Validate FD */
    if (fd < 0 || fd >= NOFILE || (fp = u.u_ofile[fd]) == NULL) {
        u.u_error = EBADF;
        return -1;
    }
    
    switch (cmd) {
    case 0:  /* F_DUPFD - Duplicate FD to lowest >= arg */
        if (arg < 0 || arg >= NOFILE) {
            u.u_error = EINVAL;
            return -1;
        }
        
        /* Find lowest available FD >= arg */
        for (i = arg; i < NOFILE; i++) {
            if (u.u_ofile[i] == NULL) {
                u.u_ofile[i] = fp;
                fp->f_count++;
                u.u_rval = i;
                return 0;
            }
        }
        u.u_error = EMFILE;
        return -1;
        
    case 1:  /* F_GETFD - Get close-on-exec flag */
        /* Not yet implemented - return 0 */
        u.u_rval = 0;
        return 0;
        
    case 2:  /* F_SETFD - Set close-on-exec flag */
        /* Not yet implemented - succeed silently */
        return 0;
        
    case 3:  /* F_GETFL - Get file status flags */
        {
            int flags = fp->f_flag & 0x03;  /* Read/write flags */
            /* Add support for O_APPEND, O_NONBLOCK flags */
            if (fp->f_flag & 02000)  /* O_APPEND */
                flags |= 02000;
            if (fp->f_flag & 04000)  /* O_NONBLOCK */
                flags |= 04000;
            u.u_rval = flags;
        }
        return 0;
        
    case 4:  /* F_SETFL - Set file status flags */
        /* Allow changing O_APPEND and O_NONBLOCK */
        {
            int newflags = arg;
            
            /* Update O_APPEND flag */
            if (newflags & 02000) {
                fp->f_flag |= 02000;
            } else {
                fp->f_flag &= ~02000;
            }
            
            /* Update O_NONBLOCK flag */
            if (newflags & 04000) {
                fp->f_flag |= 04000;
            } else {
                fp->f_flag &= ~04000;
            }
        }
        return 0;
    
    case 5:  /* F_GETLK - Get file lock (advisory locking) */
        /* Simplified - no locks held */
        {
            struct flock *lp = (struct flock *)arg;
            lp->l_type = F_UNLCK;
            lp->l_pid = 0;
        }
        return 0;
    
    case 6:  /* F_SETLK - Set file lock (non-blocking) */
        /* Advisory locking - always succeeds in simplified version */
        {
            struct flock *lp = (struct flock *)arg;
            if (lp->l_type == F_UNLCK) {
                /* Unlock succeeds */
                return 0;
            }
            /* Lock succeeds (no contention checking) */
        }
        return 0;
    
    case 7:  /* F_SETLKW - Set file lock (blocking) */
        /* Same as F_SETLK but would block if unavailable */
        /* Simplified to just succeed */
        {
            struct flock *lp = (struct flock *)arg;
            if (lp->l_type == F_UNLCK) {
                return 0;
            }
        }
        return 0;
        
    default:
        u.u_error = EINVAL;
        return -1;
    }
}

/*
 * access - Check file accessibility
 */
int sys_access(void) {
    char *fname;
    int mode;
    struct inode *ip;
    
    fname = (char *)u.u_arg[0];
    mode = u.u_arg[1];
    
    /* Look up the file */
    ip = namei(uchar, 0);
    if (ip == NULL) {
        u.u_error = ENOENT;
        return -1;
    }
    
    /* Check requested access modes */
    /* This is simplified - should use real UID, not effective UID */
    if (mode & 0x04) {  /* R_OK */
        if ((ip->i_mode & IREAD) == 0 && u.u_uid != 0) {
            iput(ip);
            u.u_error = EACCES;
            return -1;
        }
    }
    
    if (mode & 0x02) {  /* W_OK */
        if ((ip->i_mode & IWRITE) == 0 && u.u_uid != 0) {
            iput(ip);
            u.u_error = EACCES;
            return -1;
        }
    }
    
    if (mode & 0x01) {  /* X_OK */
        if ((ip->i_mode & IEXEC) == 0 && u.u_uid != 0) {
            iput(ip);
            u.u_error = EACCES;
            return -1;
        }
    }
    
    iput(ip);
    return 0;
}

/*
 * umask - Set file creation mode mask
 */
int sys_umask(void) {
    int old_cmask;
    
    old_cmask = u.u_cmask;
    u.u_cmask = u.u_arg[0] & 0777;
    u.u_rval = old_cmask;
    return 0;
}

/*
 * mkdir - Create directory
 */
int sys_mkdir(void) {
    char *dirname;
    mode_t mode;
    struct inode *ip;
    
    dirname = (char *)u.u_arg[0];
    mode = u.u_arg[1];
    
    /* Create directory inode */
    ip = namei(uchar, 1);  /* Create if doesn't exist */
    if (ip != NULL) {
        iput(ip);
        u.u_error = EEXIST;
        return -1;
    }
    
    if (u.u_error)
        return -1;
        
    /* Use maknode to create directory */
    ip = maknode((mode & ~u.u_cmask) | IFDIR);
    if (ip == NULL)
        return -1;
        
    /* Directory created successfully */
    iput(ip);
    return 0;
}

/*
 * rmdir - Remove directory
 */
int sys_rmdir(void) {
    /* For now, use unlink - should verify directory is empty */
    return unlink();
}

/*
 * getcwd - Get current working directory
 * Build path from current inode up to root
 */
int sys_getcwd(void) {
    char *buf;
    size_t size;
    char *p;
    char name[DIRSIZ];
    struct inode *ip, *parent;
    int i, j;
    
    buf = (char *)u.u_arg[0];
    size = u.u_arg[1];
    
    if (size < 2) {
        u.u_error = ERANGE;
        return -1;
    }
    
    /* Start from end of buffer and work backwards */
    p = buf + size - 1;
    *p-- = '\0';
    
    /* Get current directory inode */
    ip = u.u_cdir;
    if (ip == 0) {
        /* Fallback to root if no cdir set */
        buf[0] = '/';
        buf[1] = '\0';
        u.u_rval = (int)buf;
        return 0;
    }
    
    /* Walk up from current directory to root */
    while (ip->i_number != ROOTINO) {
        /* Find this inode's name in parent directory */
        parent = ip;
        ip = iget(ip->i_dev, ip->i_number);  /* Get parent */
        
        if (ip == 0 || ip->i_number == parent->i_number) {
            /* Error or at root */
            break;
        }
        
        /* Search parent for this directory entry */
        u.u_offset[0] = 0;
        u.u_offset[1] = 0;
        u.u_base = (caddr_t)name;
        u.u_count = DIRSIZ;
        u.u_segflg = 0;  /* Kernel space */
        
        readi(ip);  /* Read from parent inode */
        
        /* Build path string backwards */
        i = 0;
        while (name[i] && i < DIRSIZ) i++;
        
        if (p - i - 1 < buf) {
            u.u_error = ERANGE;
            return -1;
        }
        
        *p-- = '/';
        for (j = i - 1; j >= 0; j--) {
            *p-- = name[j];
        }
    }
    
    /* Handle root directory case */
    if (p == buf + size - 2) {
        /* Path is empty, we're at root */
        buf[0] = '/';
        buf[1] = '\0';
    } else if (*p != '/') {
        /* Ensure leading slash */
        *(p) = '/';
    }
    
    /* Move path to start of buffer */
    if (p != buf) {
        i = 0;
        while ((*buf++ = *p++))
            i++;
    }
    
    u.u_rval = (int)buf - i;
    return 0;
}

/*
 * pause - Wait for signal
 */
int sys_pause(void) {
    /* Sleep on a special channel */
    for (;;) {
        sleep((caddr_t)&u, PSLEP);
        /* Will be awakened by signal delivery */
        if (u.u_signal[u.u_procp->p_sig] != 1) /* Not SIG_IGN */
            break;
    }
    u.u_error = EINTR;
    return -1;
}

/*
 * alarm - Schedule alarm signal
 */
int sys_alarm(void) {
    unsigned int seconds;
    int old_alarm;
    
    seconds = u.u_arg[0];
    
    /* Get old alarm value */
    old_alarm = u.u_procp->p_alarm;
    
    /* Set new alarm */
    u.u_procp->p_alarm = seconds;
    
    /* Return previous alarm value */
    u.u_rval = old_alarm;
    return 0;
}
/*
 * sleep - Sleep for specified seconds
 * Implemented using alarm() internally
 */
int sys_sleep(void) {
    unsigned int seconds;
    unsigned int remaining;
    
    seconds = u.u_arg[0];
    
    /* Set alarm and sleep until signal */
    u.u_procp->p_alarm = seconds;
    
    /* Sleep until alarm signal wakes us */
    sleep((caddr_t)u.u_procp, PSLEP);
    
    /* Return remaining seconds */
    remaining = u.u_procp->p_alarm;
    u.u_procp->p_alarm = 0;
    
    u.u_rval = remaining;
    return 0;
}

/*
 * _exit - Terminate process immediately without cleanup
 * Different from exit() which does buffered I/O cleanup
 */
int sys_exit(void) {
    int status;
    struct proc *parent, *p;
    
    status = u.u_arg[0];
    
    /* Set exit status */
    u.u_procp->p_exit = (status & 0xFF) << 8;
    
    /* Mark process as zombie */
    u.u_procp->p_stat = SZOMB;
    
    /* Find parent process */
    for (p = &proc[0]; p < &proc[NPROC]; p++) {
        if (p->p_pid == u.u_procp->p_ppid) {
            parent = p;
            break;
        }
    }
    
    /* Wake up parent with SIGCLD (signal 17 - child process terminated) */
    if (parent)
        psignal(parent, 17);
    
    /* Context switch away - never returns */
    swtch();
    
    /* Never reached */
    return 0;
}

/*
 * symlink - Create a symbolic link
 */
int sys_symlink(void) {
    /* Arguments not used yet */
    (void)u.u_arg[0];  /* target */
    (void)u.u_arg[1];  /* linkpath */
    
    /* Simplified - symlinks not fully supported yet */
    /* Would need to create IFLNK inode and store target path */
    
    u.u_error = ENOSYS;  /* Not yet implemented */
    return -1;
}

/*
 * readlink - Read symbolic link target
 */
int sys_readlink(void) {
    /* Arguments not used yet */
    (void)u.u_arg[0];  /* path */
    (void)u.u_arg[1];  /* buf */
    (void)u.u_arg[2];  /* size */
    
    /* Simplified - readlink not fully supported yet */
    u.u_error = ENOSYS;  /* Not yet implemented */
    return -1;
}

/*
 * rename - Rename or move a file
 */
int sys_rename(void) {
    /* Arguments not used yet */
    (void)u.u_arg[0];  /* oldname */
    (void)u.u_arg[1];  /* newname */
    
    /* Simplified - rename would need directory entry manipulation */
    u.u_error = ENOSYS;  /* Not yet implemented */
    return -1;
}
