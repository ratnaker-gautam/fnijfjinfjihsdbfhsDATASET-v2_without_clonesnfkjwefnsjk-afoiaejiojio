//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

#define BAUDRATE B9600
#define TIMEOUT 1000

int main(int argc, char *argv[]) {
    int fd;
    struct termios options;
    char buf[1024];
    int nbytes;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        return 1;
    }

    if ((fd = open(argv[1], O_RDWR)) == -1) {
        perror("open");
        return 1;
    }

    if (tcgetattr(fd, &options) == -1) {
        perror("tcgetattr");
        return 1;
    }

    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;
    options.c_iflag &= ~(IXON | IXOFF | IXANY);
    options.c_oflag &= ~OPOST;
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;

    if (tcsetattr(fd, TCSANOW, &options) == -1) {
        perror("tcsetattr");
        return 1;
    }

    while (1) {
        nbytes = read(fd, buf, sizeof(buf));
        if (nbytes == -1) {
            if (errno == EAGAIN)
                continue;
            else {
                perror("read");
                return 1;
            }
        }

        buf[nbytes] = '\0';
        printf("%s", buf);
    }

    return 0;
}