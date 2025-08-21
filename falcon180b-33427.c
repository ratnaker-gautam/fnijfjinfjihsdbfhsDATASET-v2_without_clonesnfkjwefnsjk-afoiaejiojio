//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyS0"

int main() {
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR);

    if (fd < 0) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    tcgetattr(fd, &options);

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag |= (CREAD | CLOCAL);
    options.c_cflag &= ~(PARENB | CSTOPB | CSIZE);
    options.c_cflag |= CS8;
    options.c_cc[VTIME] = 5;
    options.c_cc[VMIN] = 0;

    tcsetattr(fd, TCSANOW, &options);

    while (1) {
        char buf[100];
        memset(buf, 0, sizeof(buf));

        int n = read(fd, buf, sizeof(buf));

        if (n > 0) {
            printf("Received: %s\n", buf);
        } else {
            printf("Error reading from %s\n", DEVICE);
            exit(1);
        }

        memset(buf, 0, sizeof(buf));
        sprintf(buf, "Hello, world!\n");

        int ret = write(fd, buf, strlen(buf));

        if (ret < 0) {
            printf("Error writing to %s\n", DEVICE);
            exit(1);
        }
    }

    close(fd);

    return 0;
}