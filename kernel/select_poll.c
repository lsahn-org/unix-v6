/* select_poll.c - POSIX I/O Multiplexing
 * Unix V6 x86 Port - select() and poll() Implementation
 *
 * Implements I/O multiplexing for monitoring multiple file descriptors
 * Essential for concurrent server design and event-driven programs
 */

#include "include/param.h"
#include "include/types.h"
#include "include/systm.h"
#include "include/user.h"
#include "include/file.h"
#include "include/inode.h"

/* File descriptor set */
typedef struct fd_set {
    uint32_t fds_bits[(NOFILE + 31) / 32];
} fd_set;

#define FD_SET(fd, set)     ((set)->fds_bits[(fd) / 32] |= (1 << ((fd) % 32)))
#define FD_CLR(fd, set)     ((set)->fds_bits[(fd) / 32] &= ~(1 << ((fd) % 32)))
#define FD_ISSET(fd, set)   (((set)->fds_bits[(fd) / 32] & (1 << ((fd) % 32))) != 0)
#define FD_ZERO(set)        do { int i; for (i = 0; i < (NOFILE + 31) / 32; i++) \
                                  (set)->fds_bits[i] = 0; } while (0)

/* Time structure for select timeout */
struct timeval {
    uint32_t tv_sec;    /* Seconds */
    uint32_t tv_usec;   /* Microseconds */
};

/* Poll structure */
struct pollfd {
    int fd;             /* File descriptor */
    short events;       /* Events to monitor */
    short revents;      /* Events that occurred */
};

/* Poll event flags */
#define POLLIN      1       /* Data available to read */
#define POLLOUT     2       /* Ready to write */
#define POLLERR     4       /* Error condition */
#define POLLHUP     8       /* Hangup */
#define POLLNVAL    16      /* Invalid file descriptor */

/*
 * sys_select - Monitor multiple file descriptors
 *
 * Parameters:
 *  nfds - Highest numbered FD to monitor + 1
 *  readfds - FD set for read monitoring
 *  writefds - FD set for write monitoring
 *  exceptfds - FD set for exception monitoring
 *  timeout - Timeout (NULL = block forever, 0 = no block)
 *
 * Returns:
 *  Number of ready FDs, 0 on timeout, -1 on error
 */
int sys_select(void) {
    int nfds;
    fd_set *readfds, *writefds, *exceptfds;
    struct timeval *timeout;
    int i, count = 0;
    struct file *fp;
    
    nfds = u.u_arg[0];
    readfds = (fd_set *)u.u_arg[1];
    writefds = (fd_set *)u.u_arg[2];
    exceptfds = (fd_set *)u.u_arg[3];
    timeout = (struct timeval *)u.u_arg[4];
    
    /* Validate nfds */
    if (nfds < 0 || nfds > NOFILE) {
        u.u_error = EINVAL;
        return -1;
    }
    
    /* Check each file descriptor */
    for (i = 0; i < nfds; i++) {
        fp = u.u_ofile[i];
        
        if (fp == NULL)
            continue;
        
        /* Check read availability */
        if (readfds && FD_ISSET(i, readfds)) {
            /* File is readable if:
             * - Regular file (always ready)
             * - Pipe/socket with data
             * - TTY with input available
             */
            if ((fp->f_inode->i_mode & IFMT) == IFREG) {
                /* Regular files always readable */
                count++;
            } else if ((fp->f_inode->i_mode & IFMT) == IFCHR) {
                /* Character device - simplified check */
                count++;
            }
            /* For now, always consider readable if checking */
            /* Real implementation would check buffer status */
        }
        
        /* Check write availability */
        if (writefds && FD_ISSET(i, writefds)) {
            /* File is writable if:
             * - Regular file (always ready unless read-only)
             * - Pipe/socket has buffer space
             * - TTY is ready
             */
            if ((fp->f_flag & FWRITE) != 0) {
                /* Writable files */
                if ((fp->f_inode->i_mode & IFMT) == IFREG) {
                    count++;
                } else if ((fp->f_inode->i_mode & IFMT) == IFCHR) {
                    count++;
                }
            }
        }
        
        /* Check exceptions */
        if (exceptfds && FD_ISSET(i, exceptfds)) {
            /* OOB data on sockets - not commonly used */
            /* Clear for now */
            FD_CLR(i, exceptfds);
        }
    }
    
    /* Handle timeout */
    if (timeout != NULL) {
        if (timeout->tv_sec == 0 && timeout->tv_usec == 0) {
            /* Non-blocking - return immediately */
            u.u_rval = count;
            return 0;
        }
        /* Real implementation would sleep until timeout or activity */
        /* For now, just return count immediately */
    }
    
    u.u_rval = count;
    return 0;
}

/*
 * sys_poll - Monitor multiple file descriptors (alternative to select)
 *
 * Parameters:
 *  fds - Array of pollfd structures
 *  nfds - Number of file descriptors to monitor
 *  timeout - Timeout in milliseconds (-1 = block forever)
 *
 * Returns:
 *  Number of ready FDs, 0 on timeout, -1 on error
 */
int sys_poll(void) {
    struct pollfd *fds;
    int nfds, timeout;
    int i, count = 0;
    struct file *fp;
    
    fds = (struct pollfd *)u.u_arg[0];
    nfds = u.u_arg[1];
    timeout = u.u_arg[2];
    
    /* Validate nfds */
    if (nfds < 0 || nfds > NOFILE) {
        u.u_error = EINVAL;
        return -1;
    }
    
    /* Check each file descriptor */
    for (i = 0; i < nfds; i++) {
        int fd = fds[i].fd;
        
        if (fd < 0 || fd >= NOFILE) {
            fds[i].revents = POLLNVAL;
            count++;
            continue;
        }
        
        fp = u.u_ofile[fd];
        if (fp == NULL) {
            fds[i].revents = POLLNVAL;
            count++;
            continue;
        }
        
        fds[i].revents = 0;
        
        /* Check requested events */
        if (fds[i].events & POLLIN) {
            /* Check if readable */
            if ((fp->f_flag & FREAD) != 0) {
                /* Regular files always readable */
                if ((fp->f_inode->i_mode & IFMT) == IFREG) {
                    fds[i].revents |= POLLIN;
                    count++;
                }
                /* Character devices - simplified */
                else if ((fp->f_inode->i_mode & IFMT) == IFCHR) {
                    fds[i].revents |= POLLIN;
                    count++;
                }
            }
        }
        
        if (fds[i].events & POLLOUT) {
            /* Check if writable */
            if ((fp->f_flag & FWRITE) != 0) {
                /* Regular files always writable */
                if ((fp->f_inode->i_mode & IFMT) == IFREG) {
                    fds[i].revents |= POLLOUT;
                    if ((fds[i].revents & POLLIN) == 0)
                        count++;
                }
                /* Character devices - simplified */
                else if ((fp->f_inode->i_mode & IFMT) == IFCHR) {
                    fds[i].revents |= POLLOUT;
                    if ((fds[i].revents & POLLIN) == 0)
                        count++;
                }
            }
        }
        
        /* Check for errors */
        if (fds[i].events & POLLERR) {
            /* No errors checked in simplified version */
            /* Real implementation would check error conditions */
        }
    }
    
    /* Handle timeout */
    if (timeout == 0) {
        /* Non-blocking - return immediately */
        u.u_rval = count;
        return 0;
    }
    /* timeout > 0: wait up to timeout milliseconds */
    /* timeout < 0: wait forever */
    /* Real implementation would sleep until timeout or activity */
    
    u.u_rval = count;
    return 0;
}

/*
 * FD_SET operations for user space
 * These provide inline implementations of the macros
 */

int sys_fd_set(void) {
    /* This would be used from library code */
    /* Not typically called directly from user space */
    return 0;
}

int sys_fd_clr(void) {
    /* Clear FD from set */
    return 0;
}

int sys_fd_isset(void) {
    /* Check if FD is in set */
    return 0;
}

int sys_fd_zero(void) {
    /* Zero out FD set */
    return 0;
}
