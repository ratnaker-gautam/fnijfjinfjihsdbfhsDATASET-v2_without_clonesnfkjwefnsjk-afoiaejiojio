//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <math.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

unsigned char data;
int main() {
    int fd;
    struct termios options;

    // open device
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    // configure port settings
    tcgetattr(fd, &options);
    options.c_cflag = BAUDRATE | CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    tcsetattr(fd, TCSANOW, &options);

    // main loop
    while (1) {
        // read input
        if (read(fd, &data, 1)!= 1) {
            printf("Error reading from %s\n", DEVICE);
            exit(1);
        }

        // process input
        switch (data) {
            case 'w':
                // move forward
                printf("Moving forward\n");
                break;
            case's':
                // move backward
                printf("Moving backward\n");
                break;
            case 'a':
                // move left
                printf("Moving left\n");
                break;
            case 'd':
                // move right
                printf("Moving right\n");
                break;
            case 'q':
                // stop
                printf("Stopping\n");
                break;
            case 'e':
                // takeoff
                printf("Taking off\n");
                break;
            case 'r':
                // land
                printf("Landing\n");
                break;
            default:
                // do nothing
                break;
        }
    }

    close(fd);
    return 0;
}