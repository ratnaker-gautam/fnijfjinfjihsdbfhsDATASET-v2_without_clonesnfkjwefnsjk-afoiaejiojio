//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROBOT_SPEED 10
#define MAX_ROBOT_ANGLE 90
#define ROBOT_ANGLE_STEP 1
#define ROBOT_SPEED_STEP 1

typedef struct {
    int speed;
    int angle;
} Robot;

void move_robot(Robot *robot) {
    int speed = robot->speed;
    int angle = robot->angle;

    printf("The robot is moving at a speed of %d and an angle of %d degrees.\n", speed, angle);
}

void turn_robot(Robot *robot) {
    int angle = robot->angle + ROBOT_ANGLE_STEP;

    if (angle > MAX_ROBOT_ANGLE) {
        angle = MAX_ROBOT_ANGLE;
    }

    robot->angle = angle;
}

void speed_up_robot(Robot *robot) {
    int speed = robot->speed + ROBOT_SPEED_STEP;

    if (speed > MAX_ROBOT_SPEED) {
        speed = MAX_ROBOT_SPEED;
    }

    robot->speed = speed;
}

void slow_down_robot(Robot *robot) {
    int speed = robot->speed - ROBOT_SPEED_STEP;

    if (speed < 1) {
        speed = 1;
    }

    robot->speed = speed;
}

int main() {
    Robot robot;
    robot.speed = 5;
    robot.angle = 0;

    printf("The robot is currently moving at a speed of %d and an angle of %d degrees.\n", robot.speed, robot.angle);

    move_robot(&robot);
    turn_robot(&robot);
    speed_up_robot(&robot);
    slow_down_robot(&robot);

    return 0;
}