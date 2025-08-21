//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define PI 3.14159265359

typedef struct {
    float x;
    float y;
} Point;

typedef struct {
    Point current;
    Point target;
    float speed;
    float angle;
    float turn_speed;
} Robot;

void init_robot(Robot* robot, float x, float y, float angle) {
    robot->current.x = x;
    robot->current.y = y;
    robot->target.x = 0;
    robot->target.y = 0;
    robot->speed = 0;
    robot->angle = angle;
    robot->turn_speed = 0;
}

void move_robot(Robot* robot) {
    float dx = robot->target.x - robot->current.x;
    float dy = robot->target.y - robot->current.y;
    float dist = sqrt(dx*dx + dy*dy);

    if (dist > 0.1) {
        robot->speed = dist / 10;
    } else {
        robot->speed = 0;
    }

    float turn_dist = abs(robot->angle - atan2(dy, dx));

    if (turn_dist > 0.1) {
        robot->turn_speed = turn_dist / 10;
    } else {
        robot->turn_speed = 0;
    }

    robot->current.x += robot->speed * cos(robot->angle);
    robot->current.y += robot->speed * sin(robot->angle);

    robot->angle += robot->turn_speed;

    if (robot->angle > PI) {
        robot->angle -= 2*PI;
    } else if (robot->angle < -PI) {
        robot->angle += 2*PI;
    }
}

void set_target(Robot* robot, float x, float y) {
    robot->target.x = x;
    robot->target.y = y;
}

void main() {
    srand(time(NULL));

    Robot robot;
    init_robot(&robot, 0, 0, 0);

    while (true) {
        move_robot(&robot);

        printf("Current position: (%f, %f)\n", robot.current.x, robot.current.y);
        printf("Target position: (%f, %f)\n", robot.target.x, robot.target.y);
        printf("Angle: %f\n", robot.angle);

        set_target(&robot, rand() % 100, rand() % 100);

        usleep(100000);
    }
}