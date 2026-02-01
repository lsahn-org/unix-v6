/*
 * uname.c - System information (userspace)
 */

#include "../syscalls.h"

int main(void) {
    const char msg[] = "Unix V6 x86 Port\n";
    write(1, msg, sizeof(msg) - 1);
    return 0;
}
