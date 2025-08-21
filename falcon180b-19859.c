//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main(int argc, char *argv[]) {
    int fd;
    struct termios options;
    char buffer[1024];

    fd = open(DEVICE, O_RDWR | O_NOCTTY);

    if (fd < 0) {
        printf("Error: Unable to open %s\n", DEVICE);
        return 1;
    }

    if (tcgetattr(fd, &options) < 0) {
        printf("Error: Unable to get attributes of %s\n", DEVICE);
        return 1;
    }

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(PARENB | PARODD);
    options.c_cflag |= CS8;
    options.c_cflag &= ~CRTSCTS;

    if (tcsetattr(fd, TCSANOW, &options) < 0) {
        printf("Error: Unable to set attributes of %s\n", DEVICE);
        return 1;
    }

    while (1) {
        memset(buffer, 0, sizeof(buffer));

        if (read(fd, buffer, sizeof(buffer)) < 0) {
            printf("Error: Unable to read from %s\n", DEVICE);
            return 1;
        }

        printf("%s", buffer);
    }

    close(fd);

    return 0;
}