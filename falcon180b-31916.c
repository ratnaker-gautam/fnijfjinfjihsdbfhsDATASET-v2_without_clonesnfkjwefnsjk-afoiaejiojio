//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <stdbool.h>
#include <time.h>

#define BAUDRATE B9600
#define UART_DEVICE "/dev/ttyS0"

int main(int argc, char *argv[])
{
    int fd;
    struct termios options;
    char buf[1024];
    int n;
    int count = 0;
    time_t start_time, end_time;
    double elapsed_time;

    fd = open(UART_DEVICE, O_RDWR);
    if (fd == -1) {
        perror("Error opening UART device");
        return 1;
    }

    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting UART attributes");
        return 1;
    }

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag |= (CREAD | CLOCAL);
    options.c_cflag &= ~(CSIZE | PARENB | CSTOPB);
    options.c_cflag |= CS8;

    options.c_iflag &= ~(IXON | IXOFF | IXANY);
    options.c_oflag &= ~OPOST;

    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting UART attributes");
        return 1;
    }

    while (1) {
        n = read(fd, buf, sizeof(buf));
        if (n == -1) {
            perror("Error reading from UART device");
            return 1;
        }

        if (n > 0) {
            buf[n] = '\0';
            printf("Received: %s\n", buf);
        }
    }

    close(fd);
    return 0;
}