//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double theta;
} pose_t;

typedef struct {
    pose_t pose;
    double v;
    double w;
} robot_t;

void move_forward(robot_t *robot, double distance) {
    robot->pose.x += distance * cos(robot->pose.theta);
    robot->pose.y += distance * sin(robot->pose.theta);
}

void turn_left(robot_t *robot, double angle) {
    robot->pose.theta += angle;
}

void turn_right(robot_t *robot, double angle) {
    robot->pose.theta -= angle;
}

void print_pose(robot_t *robot) {
    printf("x: %.2f, y: %.2f, theta: %.2f\n", robot->pose.x, robot->pose.y, robot->pose.theta);
}

int main() {
    robot_t robot;
    robot.pose.x = 0.0;
    robot.pose.y = 0.0;
    robot.pose.theta = 0.0;
    robot.v = 1.0;
    robot.w = 1.0;

    move_forward(&robot, 10.0);
    turn_left(&robot, PI / 2);
    move_forward(&robot, 10.0);
    turn_right(&robot, PI / 2);
    move_forward(&robot, 10.0);
    turn_left(&robot, PI / 2);
    move_forward(&robot, 10.0);
    turn_right(&robot, PI / 2);

    print_pose(&robot);

    return 0;
}