/*
 * panic.c - Userspace placeholder for kernel panic
 */

#include "../syscalls.h"

int main(void) {
    const char msg[] = "panic: not available from userspace\n";
    write(1, msg, sizeof(msg) - 1);
    return 1;
}
