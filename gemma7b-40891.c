//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_MOVEMENT_DISTANCE 10

typedef struct Robot {
    int x;
    int y;
    int direction;
} Robot;

Robot robot;

void moveRobot(int distance) {
    switch (robot.direction) {
        case 0:
            robot.x += distance;
            break;
        case 1:
            robot.y += distance;
            break;
        case 2:
            robot.x -= distance;
            break;
        case 3:
            robot.y -= distance;
            break;
    }

    if (robot.x < 0) {
        robot.x = 0;
    } else if (robot.x > MAX_MOVEMENT_DISTANCE) {
        robot.x = MAX_MOVEMENT_DISTANCE;
    }

    if (robot.y < 0) {
        robot.y = 0;
    } else if (robot.y > MAX_MOVEMENT_DISTANCE) {
        robot.y = MAX_MOVEMENT_DISTANCE;
    }
}

int main() {
    robot.x = 5;
    robot.y = 5;
    robot.direction = 0;

    moveRobot(3);

    printf("The robot's new position is: (%d, %d)\n", robot.x, robot.y);

    return 0;
}