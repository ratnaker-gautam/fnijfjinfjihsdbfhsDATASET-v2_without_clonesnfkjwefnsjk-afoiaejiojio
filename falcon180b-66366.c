//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BAUD_RATE B9600
#define DEVICE "/dev/ttyS0"

int main() {
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR);

    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        return 1;
    }

    tcgetattr(fd, &options);

    cfsetispeed(&options, BAUD_RATE);
    cfsetospeed(&options, BAUD_RATE);

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8;
    options.c_cflag |= CREAD;
    options.c_cflag |= CLOCAL;

    tcsetattr(fd, TCSANOW, &options);

    while (1) {
        char input;
        read(fd, &input, 1);

        if (input == 'a') {
            printf("Drone is taking off\n");
        } else if (input =='s') {
            printf("Drone is hovering\n");
        } else if (input == 'd') {
            printf("Drone is landing\n");
        } else if (input == 'l') {
            printf("Drone is moving left\n");
        } else if (input == 'r') {
            printf("Drone is moving right\n");
        } else if (input == 'u') {
            printf("Drone is moving up\n");
        } else if (input == 'd') {
            printf("Drone is moving down\n");
        } else {
            printf("Invalid command\n");
        }
    }

    close(fd);
    return 0;
}