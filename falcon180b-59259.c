//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0

typedef struct {
    int speed;
    int direction;
} vehicle_t;

void init_vehicle(vehicle_t* vehicle) {
    vehicle->speed = 0;
    vehicle->direction = 0;
}

void move_vehicle(vehicle_t* vehicle, int speed, int direction) {
    vehicle->speed = speed;
    vehicle->direction = direction;
}

void stop_vehicle(vehicle_t* vehicle) {
    vehicle->speed = 0;
    vehicle->direction = 0;
}

int main(int argc, char* argv[]) {
    int fd;
    struct termios options;
    vehicle_t vehicle;

    init_vehicle(&vehicle);

    if ((fd = open("/dev/ttyACM0", O_RDWR | O_NOCTTY | O_NDELAY)) == -1) {
        perror("open");
        exit(1);
    }

    if (tcgetattr(fd, &options)!= 0) {
        perror("tcgetattr");
        exit(1);
    }

    cfmakeraw(&options);
    cfsetispeed(&options, B9600);
    cfsetospeed(&options, B9600);

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("tcsetattr");
        exit(1);
    }

    while (TRUE) {
        char input[10];
        memset(input, 0, sizeof(input));

        if (read(fd, input, sizeof(input))!= -1) {
            if (strcmp(input, "forward") == 0) {
                move_vehicle(&vehicle, 100, 1);
            } else if (strcmp(input, "backward") == 0) {
                move_vehicle(&vehicle, 100, -1);
            } else if (strcmp(input, "left") == 0) {
                move_vehicle(&vehicle, 50, -1);
            } else if (strcmp(input, "right") == 0) {
                move_vehicle(&vehicle, 50, 1);
            } else if (strcmp(input, "stop") == 0) {
                stop_vehicle(&vehicle);
            }
        }
    }

    close(fd);
    return 0;
}