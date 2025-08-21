//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    tcgetattr(fd, &options);

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(CSIZE);
    options.c_cflag |= CS8;
    options.c_cflag &= ~(PARENB);
    options.c_cflag &= ~(CSTOPB);
    options.c_cflag |= (CREAD | CLOCAL);

    tcsetattr(fd, TCSANOW, &options);

    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));

    while (1) {
        int bytes_read = read(fd, buffer, sizeof(buffer));

        if (bytes_read > 0) {
            printf("Received data: %s\n", buffer);
        }
    }

    close(fd);

    return 0;
}