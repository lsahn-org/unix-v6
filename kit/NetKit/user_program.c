#include "../syscalls.h"

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    int fd = open("/dev/netloop", O_RDWR);
    if (fd < 0) {
        write(1, "netkit: failed to open /dev/netloop\n", 36);
        return 1;
    }

    const char message[] = "NetKit says hello\n";
    write(fd, message, sizeof(message) - 1);

    char buf[128];
    int n = read(fd, buf, sizeof(buf) - 1);
    if (n > 0) {
        buf[n] = '\0';
        write(1, "netkit received: ", 17);
        write(1, buf, n);
    } else {
        write(1, "netkit: no response\n", 20);
    }

    close(fd);
    return 0;
}
