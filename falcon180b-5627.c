//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROBOTS 10
#define MAX_ROBOT_SPEED 10
#define MAX_ROBOT_TURN_RATE 10
#define MAX_ROBOT_ACCELERATION 10

typedef struct {
    int x;
    int y;
    int speed;
    int turn_rate;
    int acceleration;
} Robot;

void init_robot(Robot *robot) {
    robot->x = rand() % 100;
    robot->y = rand() % 100;
    robot->speed = rand() % MAX_ROBOT_SPEED;
    robot->turn_rate = rand() % MAX_ROBOT_TURN_RATE;
    robot->acceleration = rand() % MAX_ROBOT_ACCELERATION;
}

void move_robot(Robot *robot, int direction) {
    if (direction == 1) {
        robot->x -= robot->speed;
    } else if (direction == 2) {
        robot->y -= robot->speed;
    } else if (direction == 3) {
        robot->x += robot->speed;
    } else if (direction == 4) {
        robot->y += robot->speed;
    }
}

void turn_robot(Robot *robot, int direction) {
    if (direction == 1) {
        robot->turn_rate += robot->acceleration;
    } else if (direction == 2) {
        robot->turn_rate -= robot->acceleration;
    }
}

void update_robot(Robot *robot, int direction) {
    move_robot(robot, direction);
    turn_robot(robot, direction);
}

int main() {
    srand(time(NULL));
    Robot robots[MAX_ROBOTS];
    int num_robots = rand() % MAX_ROBOTS;

    for (int i = 0; i < num_robots; i++) {
        init_robot(&robots[i]);
    }

    while (1) {
        for (int i = 0; i < num_robots; i++) {
            int direction = rand() % 4;
            update_robot(&robots[i], direction);
        }
        printf("Current robot positions:\n");
        for (int i = 0; i < num_robots; i++) {
            printf("Robot %d: (%d, %d)\n", i, robots[i].x, robots[i].y);
        }
        sleep(1);
    }

    return 0;
}