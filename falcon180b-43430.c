//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

#define BAUD 9600
#define DEV "/dev/ttyUSB0"

void main() {
    int fd;
    struct termios options;
    char buffer[100];

    fd = open(DEV, O_RDWR);
    if (fd == -1) {
        perror("Error opening device");
        exit(1);
    }

    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting device attributes");
        exit(1);
    }

    cfsetispeed(&options, BAUD);
    cfsetospeed(&options, BAUD);

    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8;

    options.c_iflag &= ~(IXON | IXOFF);

    options.c_oflag &= ~OPOST;

    tcsetattr(fd, TCSANOW, &options);

    while (1) {
        printf("Enter command: ");
        fgets(buffer, sizeof(buffer), stdin);

        if (strncmp(buffer, "forward", 7) == 0) {
            write(fd, "f", 1);
        } else if (strncmp(buffer, "reverse", 7) == 0) {
            write(fd, "b", 1);
        } else if (strncmp(buffer, "left", 4) == 0) {
            write(fd, "l", 1);
        } else if (strncmp(buffer, "right", 5) == 0) {
            write(fd, "r", 1);
        } else if (strncmp(buffer, "stop", 4) == 0) {
            write(fd, "s", 1);
        } else {
            printf("Invalid command\n");
        }
    }

    close(fd);
}