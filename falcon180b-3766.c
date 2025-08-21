//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 100
#define MIN_SPEED 50
#define ACCELERATION 5
#define DECELERATION 2
#define TURN_RADIUS 10
#define STRAIGHT_DISTANCE 50
#define TURN_ANGLE 90
#define SLEEP_TIME 10

enum {
    FORWARD = 0,
    BACKWARD = 1,
    LEFT = 2,
    RIGHT = 3
};

void move(int direction, int speed) {
    printf("Moving %s at %d km/h\n", (direction == FORWARD? "forward" : "backward"), speed);
}

void turn(int direction, int angle) {
    printf("Turning %s by %d degrees\n", (direction == LEFT? "left" : "right"), angle);
}

void remote_control_vehicle() {
    int speed = MIN_SPEED;
    int direction = FORWARD;

    while (1) {
        move(direction, speed);

        if (speed < MAX_SPEED) {
            speed += ACCELERATION;
        } else {
            speed = MAX_SPEED;
        }

        if (direction == FORWARD) {
            if (rand() % 2 == 0) {
                turn(LEFT, TURN_ANGLE);
            } else {
                turn(RIGHT, TURN_ANGLE);
            }
        } else {
            if (rand() % 2 == 0) {
                turn(RIGHT, TURN_ANGLE);
            } else {
                turn(LEFT, TURN_ANGLE);
            }
        }

        speed -= DECELERATION;
        if (speed < MIN_SPEED) {
            speed = MIN_SPEED;
        }

        direction = (direction == FORWARD)? BACKWARD : FORWARD;

        usleep(SLEEP_TIME * 1000);
    }
}

int main() {
    srand(time(NULL));

    remote_control_vehicle();

    return 0;
}