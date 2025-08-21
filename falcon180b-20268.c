//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/time.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyUSB0"
#define DELAY 1000

int main()
{
    int fd;
    struct termios options;
    char buffer[50];

    fd = open(DEVICE, O_RDWR);
    if (fd == -1) {
        perror(DEVICE);
        exit(1);
    }

    tcgetattr(fd, &options);
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;

    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag |= CREAD | CLOCAL;

    options.c_iflag &= ~(IXON | IXOFF | IXANY);

    tcsetattr(fd, TCSANOW, &options);

    while (1) {
        write(fd, "AT+CIPMUX=1\r", 11);
        usleep(DELAY);
        read(fd, buffer, 50);
        printf("%s", buffer);
    }

    close(fd);
    return 0;
}