//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROBOTS 10
#define MAX_ROBOT_SPEED 10
#define MAX_ROBOT_POWER 100
#define ROBOT_INIT_POS_X 0
#define ROBOT_INIT_POS_Y 0
#define ROBOT_INIT_SPEED 0
#define ROBOT_INIT_POWER 50

typedef struct {
    int id;
    int x;
    int y;
    int speed;
    int power;
} Robot;

void init_robot(Robot *robot) {
    srand(time(NULL));
    robot->id = rand() % MAX_ROBOTS;
    robot->x = ROBOT_INIT_POS_X;
    robot->y = ROBOT_INIT_POS_Y;
    robot->speed = ROBOT_INIT_SPEED;
    robot->power = ROBOT_INIT_POWER;
}

void move_robot(Robot *robot) {
    if (robot->speed >= MAX_ROBOT_SPEED) {
        robot->speed = MAX_ROBOT_SPEED;
    } else if (robot->speed <= -MAX_ROBOT_SPEED) {
        robot->speed = -MAX_ROBOT_SPEED;
    }

    if (robot->power >= MAX_ROBOT_POWER) {
        robot->power = MAX_ROBOT_POWER;
    } else if (robot->power <= 0) {
        robot->power = 0;
    }

    robot->x += robot->speed * robot->power;
    robot->y += robot->speed * robot->power;

    if (robot->x < 0) {
        robot->x = 0;
    } else if (robot->x > 100) {
        robot->x = 100;
    }

    if (robot->y < 0) {
        robot->y = 0;
    } else if (robot->y > 100) {
        robot->y = 100;
    }
}

int main() {
    Robot robots[MAX_ROBOTS];

    for (int i = 0; i < MAX_ROBOTS; i++) {
        init_robot(&robots[i]);
    }

    while (1) {
        for (int i = 0; i < MAX_ROBOTS; i++) {
            move_robot(&robots[i]);
            printf("Robot %d is at position (%d, %d) with speed %d and power %d\n", robots[i].id, robots[i].x, robots[i].y, robots[i].speed, robots[i].power);
        }

        sleep(1);
    }

    return 0;
}