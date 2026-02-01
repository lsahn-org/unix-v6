/*
 * help.c - Help text (userspace)
 */

#include "../syscalls.h"

int main(void) {
    const char msg[] =
        "Available commands:\n"
        "  ls [path]   - List directory contents\n"
        "  cd <dir>    - Change directory\n"
        "  pwd         - Print working directory\n"
        "  cat <file>  - Display file contents\n"
        "  echo <text> - Echo text\n"
        "  clear       - Clear screen\n"
        "  ps          - Show process ID\n"
        "  uname       - System information\n"
        "  netdemo     - NetKit demo\n"
        "  help        - This help message\n"
        "  exit        - Exit shell\n";
    write(1, msg, sizeof(msg) - 1);
    return 0;
}
