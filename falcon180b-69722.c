//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

#define UP 'w'
#define DOWN's'
#define LEFT 'a'
#define RIGHT 'd'
#define FORWARD 'f'
#define BACKWARD 'b'
#define CLOCKWISE 'c'
#define COUNTERCLOCKWISE 'z'
#define STOP 'x'

void init_termios(speed_t baud_rate) {
    struct termios termios;
    memset(&termios, 0, sizeof(termios));
    termios.c_cflag = baud_rate | CS8 | CLOCAL | CREAD;
    termios.c_iflag = IGNPAR;
    termios.c_oflag = 0;
    termios.c_lflag = 0;
    termios.c_cc[VMIN] = 1;
    termios.c_cc[VTIME] = 0;

    tcsetattr(0, TCSANOW, &termios);
}

int main(int argc, char *argv[]) {
    int fd;
    fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY | O_NDELAY);
    if(fd == -1) {
        printf("Error opening serial port\n");
        exit(1);
    }
    init_termios(B9600); // Set baud rate

    while(1) {
        char c;
        c = getchar();

        switch(c) {
            case UP:
                printf("Drone moving up\n");
                break;
            case DOWN:
                printf("Drone moving down\n");
                break;
            case LEFT:
                printf("Drone moving left\n");
                break;
            case RIGHT:
                printf("Drone moving right\n");
                break;
            case FORWARD:
                printf("Drone moving forward\n");
                break;
            case BACKWARD:
                printf("Drone moving backward\n");
                break;
            case CLOCKWISE:
                printf("Drone rotating clockwise\n");
                break;
            case COUNTERCLOCKWISE:
                printf("Drone rotating counterclockwise\n");
                break;
            case STOP:
                printf("Drone stopped\n");
                break;
            default:
                printf("Invalid command\n");
        }
    }

    close(fd);
    return 0;
}