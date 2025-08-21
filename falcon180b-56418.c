//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <termios.h>
#include <fcntl.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        perror("Error opening port");
        exit(1);
    }

    tcgetattr(fd, &options);

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag |= (CREAD | CLOCAL);
    options.c_cflag &= ~(PARENB | PARODD);
    options.c_cflag |= CS8;
    options.c_cflag &= ~CRTSCTS;
    options.c_cc[VTIME] = 5;
    options.c_cc[VMIN] = 0;

    tcsetattr(fd, TCSANOW, &options);

    while (1) {
        char buf[100];
        int nbytes;

        nbytes = read(fd, buf, sizeof(buf));

        if (nbytes > 0) {
            buf[nbytes] = '\0';
            printf("Received: %s\n", buf);
        } else if (nbytes == 0) {
            printf("Connection closed\n");
            break;
        } else {
            perror("Error reading from port");
            exit(1);
        }

        memset(buf, 0, sizeof(buf));

        if (write(fd, buf, strlen(buf))!= strlen(buf)) {
            perror("Error writing to port");
            exit(1);
        }
    }

    close(fd);
    return 0;
}