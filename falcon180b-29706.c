//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd < 0) {
        printf("Error: Unable to open %s\n", DEVICE);
        exit(1);
    }

    if (tcgetattr(fd, &options)!= 0) {
        printf("Error: Unable to get attributes for %s\n", DEVICE);
        exit(1);
    }

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;

    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag |= CREAD | CLOCAL;

    options.c_iflag = 0;
    options.c_oflag = 0;
    options.c_lflag = 0;

    options.c_cc[VMIN] = 0;
    options.c_cc[VTIME] = 5;

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Error: Unable to set attributes for %s\n", DEVICE);
        exit(1);
    }

    char buffer[1024];
    while (1) {
        int bytes_read = read(fd, buffer, sizeof(buffer));

        if (bytes_read <= 0) {
            printf("Error: Unable to read from %s\n", DEVICE);
            exit(1);
        }

        printf("Received: %s", buffer);
    }

    return 0;
}