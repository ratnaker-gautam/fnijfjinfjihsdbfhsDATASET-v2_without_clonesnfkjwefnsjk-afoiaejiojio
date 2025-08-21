//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUDRATE B9600
#define DEV "/dev/ttyUSB0"

#define FORWARD 'w'
#define BACKWARD's'
#define LEFT 'a'
#define RIGHT 'd'
#define STOP 'x'

int main() {
    int fd;
    struct termios options;

    fd = open(DEV, O_RDWR | O_NOCTTY);

    if (fd < 0) {
        printf("Error opening %s\n", DEV);
        exit(1);
    }

    tcgetattr(fd, &options);

    options.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 10;

    tcsetattr(fd, TCSANOW, &options);

    while (1) {
        char command;
        read(fd, &command, 1);

        switch (command) {
            case FORWARD:
                printf("Moving forward...\n");
                break;
            case BACKWARD:
                printf("Moving backward...\n");
                break;
            case LEFT:
                printf("Turning left...\n");
                break;
            case RIGHT:
                printf("Turning right...\n");
                break;
            case STOP:
                printf("Stopping...\n");
                break;
            default:
                printf("Invalid command.\n");
        }
    }

    close(fd);
    return 0;
}