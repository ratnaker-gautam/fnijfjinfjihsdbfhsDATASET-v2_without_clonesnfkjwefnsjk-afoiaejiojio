//Code Llama-13B DATASET v1.0 Category: Robot movement control ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

typedef struct {
    int x;
    int y;
    int direction;
} robot_t;

void move_robot(robot_t* robot, int direction) {
    switch (direction) {
        case NORTH:
            robot->y++;
            break;
        case EAST:
            robot->x++;
            break;
        case SOUTH:
            robot->y--;
            break;
        case WEST:
            robot->x--;
            break;
        default:
            break;
    }
}

void turn_robot(robot_t* robot, int direction) {
    switch (direction) {
        case NORTH:
            robot->direction = WEST;
            break;
        case EAST:
            robot->direction = NORTH;
            break;
        case SOUTH:
            robot->direction = EAST;
            break;
        case WEST:
            robot->direction = SOUTH;
            break;
        default:
            break;
    }
}

int main() {
    robot_t robot;
    robot.x = 0;
    robot.y = 0;
    robot.direction = NORTH;

    while (1) {
        move_robot(&robot, robot.direction);
        turn_robot(&robot, robot.direction);
    }

    return 0;
}