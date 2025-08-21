//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyUSB0"

int main(void) {
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    if (tcgetattr(fd, &options)!= 0) {
        perror("tcgetattr");
        return 1;
    }

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;

    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;

    options.c_cflag |= CREAD | CLOCAL;

    options.c_iflag = IGNPAR;
    options.c_oflag = 0;

    options.c_lflag = 0;

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("tcsetattr");
        return 1;
    }

    while (1) {
        char buffer[1024];
        int bytes_read = read(fd, buffer, sizeof(buffer));

        if (bytes_read <= 0) {
            if (errno!= EAGAIN) {
                perror("read");
                return 1;
            }
        } else {
            printf("Received: %s\n", buffer);
        }

        memset(buffer, 0, sizeof(buffer));
        snprintf(buffer, sizeof(buffer), "AT*GPSP=%d,%d,%d,%d,%d,%d\r\n", 0, 0, 0, 0, 0, 0);
        write(fd, buffer, strlen(buffer));

        usleep(100000);
    }

    close(fd);
    return 0;
}