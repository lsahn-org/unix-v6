/*
 * ps.c - Minimal process status (userspace)
 */

#include "../syscalls.h"

static void write_str(const char *s) {
    int len = 0;
    while (s[len]) {
        len++;
    }
    write(1, s, len);
}

static void write_uint(unsigned int v) {
    char buf[10];
    int i = 0;
    if (v == 0) {
        write(1, "0", 1);
        return;
    }
    while (v > 0 && i < (int)sizeof(buf)) {
        buf[i++] = '0' + (v % 10);
        v /= 10;
    }
    while (i > 0) {
        i--;
        write(1, &buf[i], 1);
    }
}

int main(void) {
    write_str("PID\n");
    write_uint((unsigned int)getpid());
    write_str("\n");
    return 0;
}
