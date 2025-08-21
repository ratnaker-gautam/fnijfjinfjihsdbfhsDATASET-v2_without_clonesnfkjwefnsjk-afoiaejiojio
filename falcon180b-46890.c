//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUD B9600
#define DEV "/dev/ttyUSB0"

int main()
{
    int fd;
    struct termios options;

    fd = open(DEV, O_RDWR | O_NOCTTY);
    if (fd < 0)
    {
        printf("Error opening %s\n", DEV);
        return -1;
    }

    memset(&options, 0, sizeof(options));

    options.c_cflag = BAUD | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;

    if (tcsetattr(fd, TCSANOW, &options)!= 0)
    {
        printf("Error setting options\n");
        return -1;
    }

    char buffer[1024];
    int bytes_read;

    while (1)
    {
        bytes_read = read(fd, buffer, sizeof(buffer));
        if (bytes_read > 0)
        {
            buffer[bytes_read] = '\0';
            printf("Received: %s\n", buffer);
        }
    }

    close(fd);
    return 0;
}