/* posix_test.c - POSIX Features Test Program
 * Unix V6 x86 Port
 *
 * Tests newly implemented POSIX system calls
 */

#include "syscalls.h"

/* External function declarations */
extern int waitpid(int pid, int *status, int options);
extern int getppid(void);
extern int getpgrp(void);
extern int setpgid(int pid, int pgid);
extern int setsid(void);
extern int geteuid(void);
extern int getegid(void);
extern int dup2(int oldfd, int newfd);
extern int mkdir(const char *pathname, int mode);
extern int rmdir(const char *pathname);
extern char *getcwd(char *buf, int size);
extern unsigned int alarm(unsigned int seconds);

void print(const char *s) {
    write(1, s, strlen(s));
}

void print_num(int n) {
    char buf[16];
    int i = 0;
    int negative = 0;
    
    if (n < 0) {
        negative = 1;
        n = -n;
    }
    
    if (n == 0) {
        buf[i++] = '0';
    } else {
        while (n > 0) {
            buf[i++] = '0' + (n % 10);
            n /= 10;
        }
    }
    
    if (negative) {
        buf[i++] = '-';
    }
    
    /* Reverse */
    int j;
    for (j = 0; j < i / 2; j++) {
        char tmp = buf[j];
        buf[j] = buf[i - j - 1];
        buf[i - j - 1] = tmp;
    }
    
    buf[i] = '\0';
    print(buf);
}

int strlen(const char *s) {
    int len = 0;
    while (*s++) len++;
    return len;
}

int main(void) {
    int pid, ppid, pgrp;
    int status;
    char cwd[128];
    
    print("=== POSIX Compatibility Test ===\n\n");
    
    /* Test process IDs */
    print("1. Process IDs:\n");
    pid = getpid();
    print("   PID:  "); print_num(pid); print("\n");
    
    ppid = getppid();
    print("   PPID: "); print_num(ppid); print("\n");
    
    pgrp = getpgrp();
    print("   PGRP: "); print_num(pgrp); print("\n");
    
    /* Test UIDs/GIDs */
    print("\n2. User/Group IDs:\n");
    print("   UID:  "); print_num(getuid()); print("\n");
    print("   EUID: "); print_num(geteuid()); print("\n");
    print("   GID:  "); print_num(getgid()); print("\n");
    print("   EGID: "); print_num(getegid()); print("\n");
    
    /* Test directory operations */
    print("\n3. Directory Operations:\n");
    
    if (getcwd(cwd, sizeof(cwd))) {
        print("   Current directory: ");
        print(cwd);
        print("\n");
    }
    
    print("   Creating /tmp/test_dir...\n");
    if (mkdir("/tmp/test_dir", 0755) == 0) {
        print("   SUCCESS: Directory created\n");
        
        print("   Removing /tmp/test_dir...\n");
        if (rmdir("/tmp/test_dir") == 0) {
            print("   SUCCESS: Directory removed\n");
        } else {
            print("   FAILED: Could not remove directory\n");
        }
    } else {
        print("   FAILED: Could not create directory\n");
    }
    
    /* Test fork/waitpid */
    print("\n4. Fork and Waitpid:\n");
    pid = fork();
    
    if (pid == 0) {
        /* Child process */
        print("   Child: PID=");
        print_num(getpid());
        print(", PPID=");
        print_num(getppid());
        print("\n");
        exit(42);  /* Exit with status 42 */
    } else if (pid > 0) {
        /* Parent process */
        print("   Parent: Forked child PID=");
        print_num(pid);
        print("\n");
        
        /* Wait for specific child */
        int child_pid = waitpid(pid, &status, 0);
        if (child_pid == pid) {
            print("   Parent: Child exited with status ");
            print_num((status >> 8) & 0xFF);
            print("\n");
        } else {
            print("   Parent: waitpid failed\n");
        }
    } else {
        print("   FAILED: fork() failed\n");
    }
    
    /* Test dup2 */
    print("\n5. File Descriptor Operations:\n");
    int fd1 = open("/dev/null", O_RDWR);
    if (fd1 >= 0) {
        int fd2 = dup2(fd1, 10);
        if (fd2 == 10) {
            print("   SUCCESS: dup2() duplicated FD ");
            print_num(fd1);
            print(" to FD 10\n");
            close(10);
        } else {
            print("   FAILED: dup2() failed\n");
        }
        close(fd1);
    }
    
    /* Test alarm */
    print("\n6. Alarm:\n");
    unsigned int old_alarm = alarm(5);
    print("   Set alarm for 5 seconds (previous: ");
    print_num(old_alarm);
    print(")\n");
    alarm(0);  /* Cancel it */
    
    print("\n=== All tests completed ===\n");
    
    return 0;
}
