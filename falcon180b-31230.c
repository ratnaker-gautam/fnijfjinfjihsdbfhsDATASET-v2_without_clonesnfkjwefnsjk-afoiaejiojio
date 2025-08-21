//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUD_RATE 9600
#define DEVICE_NAME "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    fd = open(DEVICE_NAME, O_RDWR | O_NOCTTY);
    if (fd == -1) {
        printf("Error opening device %s\n", DEVICE_NAME);
        exit(1);
    }

    if (tcgetattr(fd, &options) == -1) {
        printf("Error getting device attributes\n");
        exit(1);
    }

    cfsetispeed(&options, BAUD_RATE);
    cfsetospeed(&options, BAUD_RATE);

    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8;
    options.c_cflag |= CREAD | CLOCAL;
    options.c_oflag &= ~OPOST;

    if (tcsetattr(fd, TCSANOW, &options) == -1) {
        printf("Error setting device attributes\n");
        exit(1);
    }

    while (1) {
        char buffer[64];
        int bytes_read;

        bytes_read = read(fd, buffer, sizeof(buffer));
        if (bytes_read == -1) {
            printf("Error reading from device\n");
            exit(1);
        }

        printf("Received: %s\n", buffer);
    }

    close(fd);
    return 0;
}