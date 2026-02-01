/* file.h - Unix V6 x86 Port File Structure
 * Ported from original V6 file.h for PDP-11
 * Open file table entries
 */

#ifndef _FILE_H_
#define _FILE_H_

#include "param.h"
#include "types.h"

/* Forward declaration */
struct inode;

/*
 * One file structure is allocated for each open/creat/pipe call.
 * Main use is to hold the read/write pointer associated with each
 * open file.
 */
struct file {
    int8_t      f_flag;         /* File flags */
    int8_t      f_count;        /* Reference count */
    struct inode *f_inode;      /* Pointer to inode structure */
    off_t       f_offset[2];    /* Read/write character pointer (64-bit) */
};

/* File flags */
#define FREAD       01          /* File open for reading */
#define FWRITE      02          /* File open for writing */
#define FPIPE       04          /* File is a pipe */

/* File locking structure (for fcntl) */
struct flock {
    short l_type;       /* Lock type: F_RDLCK, F_WRLCK, F_UNLCK */
    short l_whence;     /* SEEK_SET, SEEK_CUR, SEEK_END */
    off_t l_start;      /* Starting offset */
    off_t l_len;        /* Length of region (0 = EOF) */
    pid_t l_pid;        /* PID of process holding lock (F_GETLK) */
};

/* Lock types */
#define F_RDLCK     0           /* Read lock */
#define F_WRLCK     1           /* Write lock */
#define F_UNLCK     2           /* Unlock */

/* Global file table */
extern struct file file[NFILE];

/*
 * File function prototypes
 */
struct file *falloc(void);
struct file *getf(int fd);
void closef(struct file *fp);

#endif /* _FILE_H_ */
