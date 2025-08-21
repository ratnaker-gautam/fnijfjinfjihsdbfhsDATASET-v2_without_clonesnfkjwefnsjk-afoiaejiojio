//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double theta;
} robot_t;

void move_forward(robot_t *robot, double distance) {
    double delta_x = distance * cos(robot->theta);
    double delta_y = distance * sin(robot->theta);

    robot->x += delta_x;
    robot->y += delta_y;
}

void turn_left(robot_t *robot, double angle) {
    robot->theta -= angle;
}

void turn_right(robot_t *robot, double angle) {
    robot->theta += angle;
}

int main() {
    robot_t robot;

    robot.x = 0;
    robot.y = 0;
    robot.theta = 0;

    move_forward(&robot, 5);
    printf("Robot is at (%lf, %lf)\n", robot.x, robot.y);

    turn_left(&robot, PI/2);
    printf("Robot turned left by 90 degrees\n");

    move_forward(&robot, 10);
    printf("Robot is at (%lf, %lf)\n", robot.x, robot.y);

    turn_right(&robot, PI/4);
    printf("Robot turned right by 45 degrees\n");

    move_forward(&robot, 15);
    printf("Robot is at (%lf, %lf)\n", robot.x, robot.y);

    return 0;
}