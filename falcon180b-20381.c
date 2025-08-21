//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MIN_SPEED 1
#define TURN_RADIUS 10
#define FORWARD_SPEED 5
#define BACKWARD_SPEED -5
#define LEFT_SPEED -5
#define RIGHT_SPEED 5

enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

void move(int direction, int speed) {
    switch (direction) {
        case UP:
            printf("Moving forward\n");
            break;
        case DOWN:
            printf("Moving backward\n");
            break;
        case LEFT:
            printf("Turning left\n");
            break;
        case RIGHT:
            printf("Turning right\n");
            break;
    }
}

int main() {
    int speed = FORWARD_SPEED;
    int direction = UP;

    srand(time(NULL));

    while (1) {
        int random_direction = rand() % 4;

        if (random_direction!= direction) {
            direction = random_direction;
            speed = (rand() % (MAX_SPEED - MIN_SPEED + 1)) + MIN_SPEED;
        }

        move(direction, speed);

        usleep(100000);
    }

    return 0;
}