//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MIN_SPEED 1
#define TURN_RADIUS 20
#define FORWARD 1
#define BACKWARD -1
#define LEFT 2
#define RIGHT 3
#define STOP 0

void move(int direction, int speed);

int main() {
    int direction = FORWARD;
    int speed = MAX_SPEED;

    printf("Remote Control Vehicle Simulation\n");
    printf("Press 'w' to increase speed,'s' to decrease speed, 'a' to turn left,\n");
    printf("'d' to turn right,'s' to stop\n");

    while (1) {
        if (direction == FORWARD) {
            move(direction, speed);
        } else if (direction == BACKWARD) {
            move(direction, speed);
        } else if (direction == LEFT) {
            rotate(LEFT, speed);
        } else if (direction == RIGHT) {
            rotate(RIGHT, speed);
        }

        if (speed > MIN_SPEED && speed < MAX_SPEED) {
            speed += 1;
        } else if (speed == MIN_SPEED) {
            speed = MAX_SPEED;
        } else {
            speed = MIN_SPEED;
        }

        printf("Current speed: %d\n", speed);
    }

    return 0;
}

void move(int direction, int speed) {
    if (direction == FORWARD) {
        printf("Vehicle moving forward...\n");
    } else if (direction == BACKWARD) {
        printf("Vehicle moving backward...\n");
    }
}

void rotate(int direction, int speed) {
    if (direction == LEFT) {
        printf("Vehicle turning left...\n");
    } else if (direction == RIGHT) {
        printf("Vehicle turning right...\n");
    }
}