//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROBOTS 10
#define MAX_ROBOT_SPEED 5
#define MAX_ROBOT_RANGE 20

typedef struct {
    int x;
    int y;
    int speed;
    int range;
} Robot;

void init_robot(Robot *robot) {
    robot->x = rand() % MAX_ROBOT_RANGE;
    robot->y = rand() % MAX_ROBOT_RANGE;
    robot->speed = rand() % MAX_ROBOT_SPEED + 1;
    robot->range = rand() % MAX_ROBOT_RANGE + 1;
}

void move_robot(Robot *robot, int direction) {
    if (direction == 0) { // Up
        robot->y -= robot->speed;
        if (robot->y < 0) {
            robot->y = MAX_ROBOT_RANGE - 1;
        }
    } else if (direction == 1) { // Down
        robot->y += robot->speed;
        if (robot->y >= MAX_ROBOT_RANGE) {
            robot->y = 0;
        }
    } else if (direction == 2) { // Left
        robot->x -= robot->speed;
        if (robot->x < 0) {
            robot->x = MAX_ROBOT_RANGE - 1;
        }
    } else if (direction == 3) { // Right
        robot->x += robot->speed;
        if (robot->x >= MAX_ROBOT_RANGE) {
            robot->x = 0;
        }
    }
}

int main() {
    srand(time(NULL));

    Robot robots[MAX_ROBOTS];

    int num_robots = rand() % MAX_ROBOTS + 1;
    for (int i = 0; i < num_robots; i++) {
        init_robot(&robots[i]);
    }

    int num_steps = rand() % 100 + 1;
    for (int step = 0; step < num_steps; step++) {
        for (int i = 0; i < num_robots; i++) {
            int direction = rand() % 4;
            move_robot(&robots[i], direction);
        }
        printf("Step %d:\n", step);
        for (int i = 0; i < num_robots; i++) {
            printf("Robot %d is at (%d,%d)\n", i, robots[i].x, robots[i].y);
        }
        printf("\n");
    }

    return 0;
}