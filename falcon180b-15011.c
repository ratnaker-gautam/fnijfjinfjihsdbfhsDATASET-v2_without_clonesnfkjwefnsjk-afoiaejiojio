//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <errno.h>

#define BAUDRATE B9600
#define DATA_BITS 8
#define PARITY NOPARITY
#define STOP_BITS ONESTOPBIT

int main()
{
    int fd;
    struct termios options;
    char *port = "/dev/ttyUSB0";

    fd = open(port, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1)
    {
        printf("Error opening port %s\n", port);
        exit(1);
    }

    tcgetattr(fd, &options);

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag &= ~CSTOPB;
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;
    options.c_iflag &= ~(IXON | IXOFF | IXANY);
    options.c_oflag &= ~OPOST;

    tcflush(fd, TCIFLUSH);
    tcsetattr(fd, TCSANOW, &options);

    while (1)
    {
        char buf[512];
        int nbytes;

        nbytes = read(fd, buf, sizeof(buf));

        if (nbytes > 0)
        {
            buf[nbytes] = '\0';
            printf("Received: %s\n", buf);
        }
    }

    close(fd);
    return 0;
}