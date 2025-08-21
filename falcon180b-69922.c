//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

#define BAUD 9600
#define DEV "/dev/ttyUSB0"

int fd;
struct termios options;

void setup_serial() {
    fd = open(DEV, O_RDWR | O_NOCTTY);
    if (fd == -1) {
        printf("Error opening serial port: %s", DEV);
        exit(1);
    }

    if (tcgetattr(fd, &options)!= 0) {
        printf("Error getting serial port attributes: %s", DEV);
        exit(1);
    }

    options.c_cflag = BAUD | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Error setting serial port attributes: %s", DEV);
        exit(1);
    }
}

int main() {
    setup_serial();

    while (1) {
        char ch;
        if (read(fd, &ch, 1)!= 1) {
            printf("Error reading from serial port: %s", DEV);
            exit(1);
        }

        if (ch == 'a') {
            printf("Drone moving forward\n");
        } else if (ch == 'd') {
            printf("Drone moving backward\n");
        } else if (ch == 'l') {
            printf("Drone moving left\n");
        } else if (ch == 'r') {
            printf("Drone moving right\n");
        } else if (ch == 'u') {
            printf("Drone moving up\n");
        } else if (ch == 'd') {
            printf("Drone moving down\n");
        } else if (ch =='s') {
            printf("Drone stopping\n");
        }
    }

    return 0;
}