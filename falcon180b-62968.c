//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

struct {
    int x;
    int y;
} robot;

void move(int dx, int dy) {
    int speed = 100;
    for (int i = 0; i < speed; i++) {
        robot.x += dx;
        robot.y += dy;
        usleep(10000);
    }
}

void turn(int angle) {
    int speed = 100;
    for (int i = 0; i < speed; i++) {
        int dx = cos(angle * PI / 180);
        int dy = sin(angle * PI / 180);
        move(dx, dy);
    }
}

void go_to(int x, int y) {
    int dx = x - robot.x;
    int dy = y - robot.y;
    int dist = sqrt(dx * dx + dy * dy);
    int steps = dist / 10;
    for (int i = 0; i < steps; i++) {
        move(dx / steps, dy / steps);
    }
}

int main() {
    int fd;
    struct termios oldtio, newtio;

    fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        perror("open");
        exit(1);
    }

    tcgetattr(fd, &oldtio);
    newtio = oldtio;
    cfsetispeed(&newtio, B9600);
    cfsetospeed(&newtio, B9600);
    newtio.c_cflag |= (CLOCAL | CREAD);
    newtio.c_cflag &= ~(PARENB | CSTOPB | CSIZE);
    newtio.c_cflag |= CS8;
    newtio.c_iflag &= ~(IXON | IXOFF | IXANY);
    tcflush(fd, TCIFLUSH);
    tcsetattr(fd, TCSANOW, &newtio);

    while (1) {
        char ch;
        read(fd, &ch, 1);
        switch (ch) {
            case 'w':
                move(0, -10);
                break;
            case's':
                move(0, 10);
                break;
            case 'a':
                turn(-90);
                break;
            case 'd':
                turn(90);
                break;
            case 'q':
                exit(0);
            default:
                break;
        }
    }

    return 0;
}