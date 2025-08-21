//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <sys/ioctl.h>

int main() {
    int fd;
    struct termios options;

    fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Error opening device\n");
        exit(1);
    }

    if (tcgetattr(fd, &options)!= 0) {
        printf("Error getting device attributes\n");
        exit(1);
    }

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(PARENB | PARODD);
    options.c_cflag |= CS8;
    options.c_cflag |= CSTOPB;
    options.c_cflag |= CREAD | CLOCAL;
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    options.c_oflag &= ~OPOST;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 10;

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Error setting device attributes\n");
        exit(1);
    }

    while (1) {
        char input[10];
        memset(input, 0, sizeof(input));
        read(fd, input, sizeof(input));
        printf("Received input: %s\n", input);
        if (strcmp(input, "on") == 0) {
            system("echo 1 > /sys/class/gpio/gpio17/value");
        } else if (strcmp(input, "off") == 0) {
            system("echo 0 > /sys/class/gpio/gpio17/value");
        }
    }

    close(fd);
    return 0;
}