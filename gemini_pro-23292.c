//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <poll.h>
#include <string.h>

static int fd;
static char buf[1024];
static int buf_len;

static void
sig_handler(int sig)
{
    if (sig == SIGIO) {
        int n;

        n = read(fd, buf, sizeof(buf));
        if (n > 0) {
            buf_len = n;
        }
    }
}

int
main(void)
{
    struct pollfd pfd;
    int ret;
    int i;

    fd = open("/dev/stdin", O_RDONLY | O_NONBLOCK);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    (void) signal(SIGIO, sig_handler);
    (void) fcntl(fd, F_SETOWN, getpid());
    (void) fcntl(fd, F_SETFL, fcntl(fd, F_GETFL) | O_ASYNC);

    pfd.fd = fd;
    pfd.events = POLLIN;

    while (1) {
        ret = poll(&pfd, 1, -1);
        if (ret < 0) {
            perror("poll");
            return -1;
        }

        if (pfd.revents & POLLIN) {
            for (i = 0; i < buf_len; i++) {
                if (buf[i] >= 'a' && buf[i] <= 'z') {
                    buf[i] -= 32;
                }
            }
            write(1, buf, buf_len);
            buf_len = 0;
        }
    }

    return 0;
}