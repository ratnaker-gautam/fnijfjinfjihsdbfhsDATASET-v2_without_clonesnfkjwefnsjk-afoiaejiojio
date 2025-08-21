//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

#define BAUD 9600
#define DEV "/dev/ttyUSB0"

int main(int argc, char *argv[]) {
    int fd;
    struct termios options;
    char *port = DEV;

    if (argc == 2) {
        port = argv[1];
    }

    fd = open(port, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        perror(port);
        exit(1);
    }

    tcgetattr(fd, &options);

    options.c_cflag = BAUD | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;

    tcsetattr(fd, TCSANOW, &options);

    while (1) {
        char buf[1024];
        int n = read(fd, buf, sizeof(buf));

        if (n <= 0) {
            break;
        }

        printf("Received: %s", buf);
    }

    close(fd);
    return 0;
}