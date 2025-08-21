//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main(int argc, char *argv[])
{
    int fd;
    struct termios options;

    if (argc!= 2)
    {
        printf("Usage: %s <device>\n", argv[0]);
        return 1;
    }

    if ((fd = open(DEVICE, O_RDWR)) < 0)
    {
        printf("Error opening %s\n", DEVICE);
        return 1;
    }

    if (tcgetattr(fd, &options) < 0)
    {
        printf("Error getting attributes for %s\n", DEVICE);
        return 1;
    }

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    if (tcsetattr(fd, TCSANOW, &options) < 0)
    {
        printf("Error setting attributes for %s\n", DEVICE);
        return 1;
    }

    printf("Connected to %s\n", DEVICE);

    while (1)
    {
        char c = getchar();

        switch (c)
        {
            case 'f':
                send(fd, "forward\n", 8, 0);
                break;

            case 'b':
                send(fd, "backward\n", 9, 0);
                break;

            case 'l':
                send(fd, "left\n", 6, 0);
                break;

            case 'r':
                send(fd, "right\n", 7, 0);
                break;

            case's':
                send(fd, "stop\n", 6, 0);
                break;

            default:
                printf("Invalid command\n");
        }
    }

    return 0;
}