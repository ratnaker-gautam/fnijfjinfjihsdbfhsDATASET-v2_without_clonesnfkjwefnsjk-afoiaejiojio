//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <errno.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main(int argc, char *argv[]) {
    int fd;
    struct termios options;
    char buffer[1024];

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        perror("Error opening device");
        exit(1);
    }

    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting device attributes");
        exit(1);
    }

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting device attributes");
        exit(1);
    }

    printf("Connected to device %s\n", DEVICE);

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        if (read(fd, buffer, sizeof(buffer)) < 0) {
            perror("Error reading from device");
            exit(1);
        }
        printf("Received data: %s\n", buffer);
    }

    close(fd);

    return 0;
}