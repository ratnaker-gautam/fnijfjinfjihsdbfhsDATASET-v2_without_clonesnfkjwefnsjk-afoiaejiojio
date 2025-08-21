//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

#define BAUD 9600
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Error opening device");
        exit(1);
    }

    memset(&options, 0, sizeof(options));
    options.c_cflag = BAUD | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 10;

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting options");
        exit(1);
    }

    while (1) {
        char buffer[100];
        int nbytes;

        nbytes = read(fd, buffer, sizeof(buffer));
        if (nbytes == -1) {
            if (errno == EAGAIN)
                continue;
            else {
                perror("Error reading from device");
                exit(1);
            }
        }

        printf("Received: %s\n", buffer);
    }

    return 0;
}