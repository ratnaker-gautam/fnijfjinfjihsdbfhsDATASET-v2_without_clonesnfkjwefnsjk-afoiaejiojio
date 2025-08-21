//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: ephemeral
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUD 9600

int main() {
    int fd;
    struct termios oldtio;

    fd = open("/dev/ttyACM0", O_RDWR | O_NOCTTY | O_SYNC);
    tcgetattr(fd, &oldtio);

    cfsetispeed(&oldtio, BAUD);
    cfsetospeed(&oldtio, BAUD);

    oldtio.c_cflag &= ~PARENB;
    oldtio.c_cflag &= ~CSTOPB;
    oldtio.c_cflag &= ~CSIZE;
    oldtio.c_cflag |= CS8;

    oldtio.c_cflag &= ~CRTSCTS;
    oldtio.c_cflag |= CRTSCTS;

    oldtio.c_cflag &= ~CREAD;
    oldtio.c_cflag |= CREAD;

    oldtio.c_cflag &= ~PARODD;
    oldtio.c_cflag |= PARODD;

    oldtio.c_cflag &= ~CLOCAL;
    oldtio.c_cflag |= CLOCAL;

    tcflush(fd, TCIFLUSH);
    tcsetattr(fd, TCSANOW, &oldtio);

    printf("Ready to control the drone!\n");

    while (1) {
        char c = fgetc(fd);
        if (c == 'w') {
            write(fd, "move forward\n", 13);
        } else if (c =='s') {
            write(fd, "move backward\n", 13);
        } else if (c == 'a') {
            write(fd, "turn left\n", 13);
        } else if (c == 'd') {
            write(fd, "turn right\n", 13);
        } else if (c == 'q') {
            write(fd, "land\n", 6);
            break;
        }
    }

    close(fd);
    tcsetattr(fd, TCSANOW, &oldtio);
    tcflush(fd, TCIFLUSH);
    close(fd);

    printf("Drone remote control program ended.\n");

    return 0;
}