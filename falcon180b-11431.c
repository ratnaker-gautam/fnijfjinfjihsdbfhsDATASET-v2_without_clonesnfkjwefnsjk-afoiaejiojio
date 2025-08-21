//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define BAUDRATE B9600
#define MODEMDEVICE "/dev/ttyUSB0"
#define TIMEOUT 1000

#define FORWARD 0x41
#define BACKWARD 0x44
#define LEFT 0x42
#define RIGHT 0x43
#define STOP 0x40

int main() {
    int fd;
    struct termios options;

    fd = open(MODEMDEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd < 0) {
        printf("Error: could not open %s\n", MODEMDEVICE);
        exit(1);
    }

    memset(&options, 0, sizeof(struct termios));
    options.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = TIMEOUT / 100;

    tcsetattr(fd, TCSANOW, &options);

    char c;
    while (1) {
        read(fd, &c, 1);
        if (c == FORWARD) {
            printf("Moving forward\n");
        } else if (c == BACKWARD) {
            printf("Moving backward\n");
        } else if (c == LEFT) {
            printf("Turning left\n");
        } else if (c == RIGHT) {
            printf("Turning right\n");
        } else if (c == STOP) {
            printf("Stopping\n");
        } else {
            printf("Unknown command: %c\n", c);
        }
    }

    close(fd);
    return 0;
}