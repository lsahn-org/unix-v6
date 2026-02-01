/* dirent.h - POSIX Directory Entries
 * Unix V6 x86 Port - POSIX Compliance Layer
 */

#ifndef _UNIX_DIRENT_H
#define _UNIX_DIRENT_H

#include <unix/types.h>
#include <unix/param.h>

/* Directory entry structure */
struct dirent {
    ino_t   d_ino;              /* Inode number */
    char    d_name[DIRSIZ + 1]; /* Null-terminated file name */
};

/* Directory stream (opaque to applications) */
typedef struct {
    int     dd_fd;              /* File descriptor for directory */
    int     dd_loc;             /* Offset in block */
    int     dd_size;            /* Amount of valid data */
    char    *dd_buf;            /* Directory block buffer */
    long    dd_seek;            /* Magic cookie for seekdir */
} DIR;

/* Function prototypes */
DIR            *opendir(const char *dirname);
struct dirent  *readdir(DIR *dirp);
int             readdir_r(DIR *dirp, struct dirent *entry, struct dirent **result);
void            rewinddir(DIR *dirp);
int             closedir(DIR *dirp);
long            telldir(DIR *dirp);
void            seekdir(DIR *dirp, long loc);

#endif /* _UNIX_DIRENT_H */
