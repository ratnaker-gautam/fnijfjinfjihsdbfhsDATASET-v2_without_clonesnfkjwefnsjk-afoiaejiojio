//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <unistd.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point current;
    Point target;
    int speed;
    int direction;
} Robot;

void init_robot(Robot* robot, int x, int y, int speed, int direction) {
    robot->current.x = x;
    robot->current.y = y;
    robot->speed = speed;
    robot->direction = direction;
}

void move_robot(Robot* robot) {
    Point delta = {0, 0};

    if (robot->direction == 0) {
        delta.x = 1;
    } else if (robot->direction == 1) {
        delta.y = 1;
    } else if (robot->direction == 2) {
        delta.x = -1;
    } else {
        delta.y = -1;
    }

    robot->current.x += delta.x * robot->speed;
    robot->current.y += delta.y * robot->speed;
}

int main() {
    srand(time(NULL));

    Robot robot = {0};
    init_robot(&robot, 0, 0, 1, rand() % 4);

    while (1) {
        system("clear");
        printf("Current position: (%d, %d)\n", robot.current.x, robot.current.y);
        printf("Target position: (%d, %d)\n", robot.target.x, robot.target.y);

        move_robot(&robot);

        if (robot.current.x == robot.target.x && robot.current.y == robot.target.y) {
            printf("Reached target position.\n");
            break;
        }

        usleep(100000);
    }

    return 0;
}