//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUD_RATE B115200
#define SERIAL_DEVICE "/dev/ttyUSB0"

int main(void) {
    int fd;
    struct termios options;

    fd = open(SERIAL_DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        printf("Error: Unable to open serial device\n");
        return 1;
    }

    tcgetattr(fd, &options);

    cfsetispeed(&options, BAUD_RATE);
    cfsetospeed(&options, BAUD_RATE);

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(CSIZE);
    options.c_cflag |= CS8;
    options.c_cflag &= ~(PARENB);
    options.c_cflag &= ~(CSTOPB);
    options.c_cflag &= ~(CRTSCTS);

    tcsetattr(fd, TCSANOW, &options);

    while(1) {
        char ch;
        read(fd, &ch, 1);
        if(ch == 'a') {
            printf("Drone is taking off!\n");
        }
        else if(ch =='s') {
            printf("Drone is hovering!\n");
        }
        else if(ch == 'd') {
            printf("Drone is landing!\n");
        }
        else if(ch == 'l') {
            printf("Drone is moving left!\n");
        }
        else if(ch == 'r') {
            printf("Drone is moving right!\n");
        }
        else if(ch == 'u') {
            printf("Drone is moving up!\n");
        }
        else if(ch == 'd') {
            printf("Drone is moving down!\n");
        }
        else {
            printf("Invalid command received!\n");
        }
    }

    close(fd);

    return 0;
}