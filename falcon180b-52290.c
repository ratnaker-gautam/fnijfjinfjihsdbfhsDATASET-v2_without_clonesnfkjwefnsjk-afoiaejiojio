//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BAUD 9600
#define DEV "/dev/ttyS0"

int main() {
    int fd;
    struct termios options;

    fd = open(DEV, O_RDWR);
    if (fd < 0) {
        printf("Error opening %s\n", DEV);
        exit(1);
    }

    if (tcgetattr(fd, &options) < 0) {
        printf("Error getting attributes\n");
        exit(1);
    }

    options.c_cflag = BAUD | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 10;

    if (tcsetattr(fd, TCSANOW, &options) < 0) {
        printf("Error setting attributes\n");
        exit(1);
    }

    while (1) {
        char c;
        read(fd, &c, 1);
        switch (c) {
            case 'a':
                printf("Moving forward\n");
                break;
            case 'b':
                printf("Moving backward\n");
                break;
            case 'l':
                printf("Turning left\n");
                break;
            case 'r':
                printf("Turning right\n");
                break;
            case's':
                printf("Stopping\n");
                break;
            default:
                printf("Invalid command\n");
        }
    }

    return 0;
}