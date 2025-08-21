//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROBOTS 10
#define MAX_COMMANDS 100
#define ROBOT_SPEED 10
#define TURN_SPEED 20

typedef struct {
    int x;
    int y;
    int angle;
    int speed;
} Robot;

void init_robot(Robot* robot, int x, int y, int angle, int speed) {
    robot->x = x;
    robot->y = y;
    robot->angle = angle;
    robot->speed = speed;
}

void move_robot(Robot* robot) {
    robot->x += robot->speed * cos(robot->angle);
    robot->y += robot->speed * sin(robot->angle);
}

void turn_robot(Robot* robot, int delta_angle) {
    robot->angle += delta_angle;
}

int main() {
    srand(time(NULL));

    Robot robots[MAX_ROBOTS];
    int num_robots = rand() % MAX_ROBOTS + 1;

    for (int i = 0; i < num_robots; i++) {
        int x = rand() % 1000 - 500;
        int y = rand() % 1000 - 500;
        int angle = rand() % 360;
        int speed = rand() % 100 + 1;

        init_robot(&robots[i], x, y, angle, speed);
    }

    int num_commands = rand() % MAX_COMMANDS + 1;

    for (int i = 0; i < num_commands; i++) {
        int robot_index = rand() % num_robots;
        int delta_angle = rand() % 360;

        turn_robot(&robots[robot_index], delta_angle);
    }

    for (int i = 0; i < num_robots; i++) {
        for (int j = 0; j < 10; j++) {
            move_robot(&robots[i]);
            printf("Robot %d at (%d, %d)\n", i, robots[i].x, robots[i].y);
        }
    }

    return 0;
}