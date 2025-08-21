//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 100
#define MIN_SPEED 50
#define ACCELERATION 5
#define DECELERATION 2
#define TURN_RADIUS 50
#define TURN_SPEED 10
#define FORWARD_SPEED 100
#define BACKWARD_SPEED -100

#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

void move_forward(int speed) {
    printf("Moving forward at %d\n", speed);
}

void move_backward(int speed) {
    printf("Moving backward at %d\n", speed);
}

void turn_left(int speed) {
    printf("Turning left at %d\n", speed);
}

void turn_right(int speed) {
    printf("Turning right at %d\n", speed);
}

void accelerate(int speed) {
    printf("Accelerating to %d\n", speed);
}

void decelerate(int speed) {
    printf("Decelerating to %d\n", speed);
}

void main() {
    int speed = MIN_SPEED;
    int turn_radius = TURN_RADIUS;
    int turn_speed = TURN_SPEED;
    int direction = FORWARD_SPEED;
    int throttle = 0;
    int steering = 0;

    srand(time(NULL));

    while (1) {
        printf("Current speed: %d\n", speed);
        printf("Current direction: %d\n", direction);

        if (throttle == 0 && speed < MAX_SPEED) {
            accelerate(speed + ACCELERATION);
        } else if (throttle == 1 && speed > MIN_SPEED) {
            decelerate(speed - DECELERATION);
        }

        if (steering == 0 && turn_radius < TURN_RADIUS) {
            turn_left(turn_speed);
        } else if (steering == 1 && turn_radius > -TURN_RADIUS) {
            turn_right(turn_speed);
        }

        if (direction == FORWARD_SPEED) {
            move_forward(speed);
        } else if (direction == BACKWARD_SPEED) {
            move_backward(speed);
        }

        throttle = rand() % 2;
        steering = rand() % 2;
        turn_radius = rand() % (2 * TURN_RADIUS) - TURN_RADIUS;
        direction = rand() % 2? FORWARD_SPEED : BACKWARD_SPEED;

        usleep(100000);
    }
}