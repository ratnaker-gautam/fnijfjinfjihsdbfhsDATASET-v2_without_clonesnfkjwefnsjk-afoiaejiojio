//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <errno.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"
#define TIMEOUT 1000

struct termios options;

int main() {
    int fd;
    char buf[1024];

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        perror("open");
        return 1;
    }

    if (tcgetattr(fd, &options)!= 0) {
        perror("tcgetattr");
        return 2;
    }

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag |= CREAD | CLOCAL;
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;
    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag &= ~HUPCL;

    options.c_iflag = IGNPAR;
    options.c_oflag = 0;

    options.c_lflag = 0;

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("tcsetattr");
        return 3;
    }

    while (1) {
        memset(buf, 0, sizeof(buf));
        read(fd, buf, sizeof(buf));

        printf("Received: %s\n", buf);
    }

    return 0;
}