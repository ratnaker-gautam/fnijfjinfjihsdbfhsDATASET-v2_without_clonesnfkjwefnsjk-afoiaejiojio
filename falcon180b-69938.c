//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <signal.h>

#define BAUD 9600
#define DEVICE "/dev/ttyS0"

int fd;

void init_serial(void) {
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror(DEVICE);
        exit(1);
    }

    if (tcgetattr(fd, &options)!= 0) {
        perror("tcgetattr");
        exit(1);
    }

    cfsetospeed(&options, BAUD);
    cfsetispeed(&options, BAUD);

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(PARENB | CSTOPB | CSIZE);
    options.c_cflag |= CS8;
    options.c_iflag |= (IGNBRK | IGNPAR);
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("tcsetattr");
        exit(1);
    }
}

void cleanup(int signo) {
    close(fd);
    exit(0);
}

int main(void) {
    init_serial();

    signal(SIGINT, cleanup);

    while (1) {
        char buf[512];
        int bytes_read;

        if ((bytes_read = read(fd, buf, sizeof(buf))) <= 0) {
            perror("read");
            exit(1);
        }

        buf[bytes_read - 1] = '\0';
        printf("Received: %s\n", buf);
    }

    return 0;
}