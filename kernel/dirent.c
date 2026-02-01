/* dirent.c - POSIX Directory Operations
 * Unix V6 x86 Port - Directory Stream Support
 */

#include "include/param.h"
#include "include/types.h"
#include "include/systm.h"
#include "include/user.h"
#include "include/inode.h"
#include "include/file.h"

/* External function declarations */
extern int uchar(void);
extern void readi(struct inode *ip);
extern int access(struct inode *ip, int mode);
extern struct file *falloc(void);
extern void closef(struct file *fp);

/* Directory stream structure */
struct dirstream {
    int     dd_fd;          /* File descriptor */
    int     dd_loc;         /* Offset in current buffer */
    int     dd_size;        /* Bytes in current buffer */
    long    dd_seek;        /* Current position */
    char    dd_buf[512];    /* Buffer for directory entries */
};

/* Maximum number of open directory streams */
#define MAXDIR  16
static struct dirstream dirstreams[MAXDIR];

/*
 * opendir - Open directory stream
 */
int sys_opendir(void) {
    char *dirname;
    struct inode *ip;
    struct file *fp;
    struct dirstream *dirp;
    int fd, i;
    
    dirname = (char *)u.u_arg[0];
    
    /* Find free directory stream slot */
    dirp = NULL;
    for (i = 0; i < MAXDIR; i++) {
        if (dirstreams[i].dd_fd == -1) {
            dirp = &dirstreams[i];
            break;
        }
    }
    
    if (dirp == NULL) {
        u.u_error = EMFILE;
        return -1;
    }
    
    /* Look up directory */
    ip = namei(uchar, 0);
    if (ip == NULL)
        return -1;
        
    /* Verify it's a directory */
    if ((ip->i_mode & IFMT) != IFDIR) {
        iput(ip);
        u.u_error = ENOTDIR;
        return -1;
    }
    
    /* Open the directory file */
    if (access(ip, IREAD) < 0) {
        iput(ip);
        return -1;
    }
    
    /* Allocate file descriptor */
    fp = falloc();
    if (fp == NULL) {
        iput(ip);
        return -1;
    }
    
    /* Find FD number */
    for (fd = 0; fd < NOFILE; fd++) {
        if (u.u_ofile[fd] == fp)
            break;
    }
    
    /* Initialize directory stream */
    dirp->dd_fd = fd;
    dirp->dd_loc = 0;
    dirp->dd_size = 0;
    dirp->dd_seek = 0;
    
    /* Set up file structure */
    fp->f_flag = FREAD;
    fp->f_inode = ip;
    fp->f_offset[0] = 0;
    fp->f_offset[1] = 0;
    
    /* Return pointer to directory stream */
    u.u_rval = (int)dirp;
    return 0;
}

/*
 * readdir - Read directory entry
 */
int sys_readdir(void) {
    struct dirstream *dirp;
    struct file *fp;
    struct {
        ino_t   inum;
        char    name[DIRSIZ];
    } dirent;
    static struct {
        ino_t   d_ino;
        char    d_name[DIRSIZ + 1];
    } result;
    int n;
    
    dirp = (struct dirstream *)u.u_arg[0];
    
    /* Validate directory stream */
    if (dirp < dirstreams || dirp >= &dirstreams[MAXDIR]) {
        u.u_error = EBADF;
        return -1;
    }
    
    if (dirp->dd_fd < 0 || dirp->dd_fd >= NOFILE) {
        u.u_error = EBADF;
        return -1;
    }
    
    fp = u.u_ofile[dirp->dd_fd];
    if (fp == NULL) {
        u.u_error = EBADF;
        return -1;
    }
    
    /* Read next directory entry */
    u.u_base = (caddr_t)&dirent;
    u.u_count = sizeof(dirent);
    u.u_offset[0] = fp->f_offset[0];
    u.u_offset[1] = fp->f_offset[1];
    u.u_segflg = 1;  /* Kernel space */
    
    readi(fp->f_inode);
    
    if (u.u_error || u.u_count == sizeof(dirent)) {
        /* EOF or error */
        return 0;
    }
    
    /* Update file offset */
    fp->f_offset[0] = u.u_offset[0];
    fp->f_offset[1] = u.u_offset[1];
    
    /* Skip empty entries (inum == 0) */
    if (dirent.inum == 0) {
        /* Try next entry */
        return sys_readdir();
    }
    
    /* Copy to result structure */
    result.d_ino = dirent.inum;
    for (n = 0; n < DIRSIZ && dirent.name[n]; n++) {
        result.d_name[n] = dirent.name[n];
    }
    result.d_name[n] = '\0';
    
    /* Return pointer to result */
    u.u_rval = (int)&result;
    return 0;
}

/*
 * closedir - Close directory stream
 */
int sys_closedir(void) {
    struct dirstream *dirp;
    struct file *fp;
    int fd;
    
    dirp = (struct dirstream *)u.u_arg[0];
    
    /* Validate directory stream */
    if (dirp < dirstreams || dirp >= &dirstreams[MAXDIR]) {
        u.u_error = EBADF;
        return -1;
    }
    
    fd = dirp->dd_fd;
    if (fd < 0 || fd >= NOFILE) {
        u.u_error = EBADF;
        return -1;
    }
    
    fp = u.u_ofile[fd];
    if (fp != NULL) {
        u.u_ofile[fd] = NULL;
        closef(fp);
    }
    
    /* Mark stream as free */
    dirp->dd_fd = -1;
    
    return 0;
}

/*
 * rewinddir - Reset directory stream
 */
int sys_rewinddir(void) {
    struct dirstream *dirp;
    struct file *fp;
    
    dirp = (struct dirstream *)u.u_arg[0];
    
    /* Validate directory stream */
    if (dirp < dirstreams || dirp >= &dirstreams[MAXDIR]) {
        u.u_error = EBADF;
        return -1;
    }
    
    if (dirp->dd_fd < 0 || dirp->dd_fd >= NOFILE) {
        u.u_error = EBADF;
        return -1;
    }
    
    fp = u.u_ofile[dirp->dd_fd];
    if (fp == NULL) {
        u.u_error = EBADF;
        return -1;
    }
    
    /* Reset file position */
    fp->f_offset[0] = 0;
    fp->f_offset[1] = 0;
    dirp->dd_loc = 0;
    dirp->dd_size = 0;
    dirp->dd_seek = 0;
    
    return 0;
}

/*
 * dirinit - Initialize directory stream table
 */
void dirinit(void) {
    int i;
    
    for (i = 0; i < MAXDIR; i++) {
        dirstreams[i].dd_fd = -1;
    }
}
