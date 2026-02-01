#include "../syscalls.h"

int main(void) {
    const char message[] = "Hello from netdemo\n";
    int fd = open("/dev/netloop", O_RDWR);
    if (fd < 0) {
        write(1, "netdemo: failed to open /dev/netloop\n", 38);
        return 1;
    }

    write(fd, message, sizeof(message) - 1);

    char buf[128];
    int n = read(fd, buf, sizeof(buf) - 1);
    if (n > 0) {
        buf[n] = '\0';
        write(1, "netdemo received: ", 19);
        write(1, buf, n);
    } else {
        write(1, "netdemo: no response\n", 21);
    }

    close(fd);
    return 0;
}
