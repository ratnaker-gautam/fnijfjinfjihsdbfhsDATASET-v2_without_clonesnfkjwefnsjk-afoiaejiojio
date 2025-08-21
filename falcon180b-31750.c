//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/time.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <errno.h>

#define BAUD B115200
#define DEVICE "/dev/ttyUSB0"

int main()
{
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1)
    {
        perror(DEVICE);
        exit(1);
    }

    if (tcgetattr(fd, &options)!= 0)
    {
        perror("tcgetattr");
        exit(1);
    }

    cfsetispeed(&options, BAUD);
    cfsetospeed(&options, BAUD);

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(PARENB | CSTOPB | CSIZE);
    options.c_cflag |= CS8;
    options.c_lflag = 0;
    options.c_oflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;

    if (tcsetattr(fd, TCSANOW, &options)!= 0)
    {
        perror("tcsetattr");
        exit(1);
    }

    char command[] = "AT\r";
    write(fd, command, strlen(command));

    sleep(1);

    char response[100];
    int bytes_read;

    if ((bytes_read = read(fd, response, 100))!= 0)
    {
        response[bytes_read - 1] = '\0';
        printf("Response: %s\n", response);
    }

    close(fd);

    return 0;
}