//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MIN_SPEED 1
#define ACCELERATION 0.1
#define DECELERATION 0.1
#define TURN_SPEED 0.1
#define STRAIGHT_SPEED 0.2
#define SLEEP_TIME 50

enum direction {
    LEFT,
    RIGHT,
    STRAIGHT,
    STOP
};

void go_straight(int speed) {
    printf("Going straight at %d km/h\n", speed);
}

void turn_left(int speed) {
    printf("Turning left at %d km/h\n", speed);
}

void turn_right(int speed) {
    printf("Turning right at %d km/h\n", speed);
}

void stop_vehicle() {
    printf("Stopping the vehicle\n");
}

void remote_control(int speed, enum direction direction) {
    switch (direction) {
        case LEFT:
            turn_left(speed);
            break;
        case RIGHT:
            turn_right(speed);
            break;
        case STRAIGHT:
            go_straight(speed);
            break;
        case STOP:
            stop_vehicle();
            break;
    }
}

int main() {
    srand(time(NULL));
    int speed = MIN_SPEED;
    enum direction direction = STOP;

    while (1) {
        remote_control(speed, direction);

        if (direction == STOP) {
            speed = MIN_SPEED;
        } else {
            speed += ACCELERATION;
        }

        if (speed > MAX_SPEED) {
            speed = MAX_SPEED;
        } else if (speed < MIN_SPEED) {
            speed = MIN_SPEED;
        }

        direction = (enum direction) rand() % 4;

        usleep(SLEEP_TIME * 1000);
    }

    return 0;
}