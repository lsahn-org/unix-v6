/*
 * netloop.c - Simple loopback character device
 *
 * Unix V6 x86 Port
 * Provides a very small “network” device that echoes writes back with a prefix.
 *
 * This demonstrates how to hook a new character driver + reroute userspace traffic
 * into a pseudo-network channel without needing real hardware.
 */

#include "include/types.h"
#include "include/param.h"
#include "include/conf.h"
#include "include/user.h"
#include "include/systm.h"

#define NETLOOP_BUFFER 256

static char netloop_incoming[NETLOOP_BUFFER];
static int netloop_incoming_len;
static char netloop_response[NETLOOP_BUFFER];
static int netloop_response_len;

extern int fubyte(caddr_t addr);
extern int subyte(caddr_t addr, int val);

static void netloop_build_response(void) {
    const char prefix[] = "NET> ";
    int idx = 0;
    for (int i = 0; i < (int)(sizeof(prefix) - 1) && idx < NETLOOP_BUFFER - 1; i++) {
        netloop_response[idx++] = prefix[i];
    }
    for (int i = 0; i < netloop_incoming_len && idx < NETLOOP_BUFFER - 1; i++) {
        netloop_response[idx++] = netloop_incoming[i];
    }
    if (idx == 0 || netloop_response[idx - 1] != '\n') {
        netloop_response[idx++] = '\n';
    }
    netloop_response_len = idx;
    if (idx < NETLOOP_BUFFER) {
        netloop_response[idx] = 0;
    }
    netloop_incoming_len = 0;
}

static int netloop_open(dev_t dev, int flag) {
    (void)dev;
    (void)flag;
    return 0;
}

static int netloop_close(dev_t dev, int flag) {
    (void)dev;
    (void)flag;
    return 0;
}

static int netloop_read(dev_t dev) {
    (void)dev;
    if (netloop_response_len == 0) {
        return 0;
    }

    int to_copy = netloop_response_len;
    if (to_copy > (int)u.u_count) {
        to_copy = u.u_count;
    }

    caddr_t base = u.u_base;
    for (int i = 0; i < to_copy; i++) {
        if (subyte(base + i, netloop_response[i]) < 0) {
            u.u_error = EFAULT;
            return -1;
        }
    }

    u.u_base += to_copy;
    u.u_count -= to_copy;

    if (to_copy == netloop_response_len) {
        netloop_response_len = 0;
    } else {
        for (int i = to_copy; i < netloop_response_len; i++) {
            netloop_response[i - to_copy] = netloop_response[i];
        }
        netloop_response_len -= to_copy;
    }

    return 0;
}

static int netloop_write(dev_t dev) {
    (void)dev;
    while (u.u_count > 0 && netloop_incoming_len < NETLOOP_BUFFER - 1) {
        int c = fubyte(u.u_base++);
        if (c < 0) {
            u.u_error = EFAULT;
            return -1;
        }
        netloop_incoming[netloop_incoming_len++] = (char)c;
        u.u_count--;
        if (c == '\n') {
            break;
        }
    }

    /* Consume remaining data even if buffer is full so the syscall behaves */
    while (u.u_count > 0) {
        if (fubyte(u.u_base++) < 0) {
            u.u_error = EFAULT;
            return -1;
        }
        u.u_count--;
    }

    if (netloop_incoming_len > 0) {
        netloop_build_response();
    }

    return 0;
}

struct cdevsw netloop_cdevsw = {
    .d_open = netloop_open,
    .d_close = netloop_close,
    .d_read = netloop_read,
    .d_write = netloop_write,
    .d_sgtty = nodev,
};
