//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#define BUF_SIZE 1024
#define DELAY 20000 // in microseconds

int main() {
    int fd;
    struct termios oldtio, newtio;
    char buf[BUF_SIZE];
    int n;

    fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    if (tcgetattr(fd, &oldtio) < 0) {
        perror("tcgetattr");
        exit(1);
    }

    newtio = oldtio;
    cfsetispeed(&newtio, B9600);
    cfsetospeed(&newtio, B9600);

    if (tcsetattr(fd, TCSANOW, &newtio) < 0) {
        perror("tcsetattr");
        exit(1);
    }

    while (1) {
        memset(buf, 0, BUF_SIZE);
        n = read(fd, buf, BUF_SIZE);
        if (n < 0) {
            perror("read");
            exit(1);
        }

        if (n > 0) {
            printf("Received: %s\n", buf);
        }

        usleep(DELAY);
    }

    close(fd);
    return 0;
}