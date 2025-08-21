//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <errno.h>

#define BAUDRATE B9600
#define DEV "/dev/ttyUSB0"

void init_serial(int fd) {
    struct termios options;
    tcgetattr(fd, &options);
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);
    options.c_cflag &= ~(CSIZE);
    options.c_cflag |= CS8;
    options.c_cflag |= CREAD;
    options.c_cflag |= CLOCAL;
    tcsetattr(fd, TCSANOW, &options);
}

int main() {
    int fd;
    struct termios options;

    fd = open(DEV, O_RDWR);
    if (fd == -1) {
        printf("Error: Unable to open %s\n", DEV);
        exit(1);
    }

    init_serial(fd);

    while (1) {
        char c;
        read(fd, &c, 1);
        if (c == 'a') {
            printf("Forward\n");
        } else if (c =='s') {
            printf("Backward\n");
        } else if (c == 'd') {
            printf("Left\n");
        } else if (c == 'f') {
            printf("Right\n");
        } else if (c == 'q') {
            printf("Stop\n");
        }
    }

    return 0;
}