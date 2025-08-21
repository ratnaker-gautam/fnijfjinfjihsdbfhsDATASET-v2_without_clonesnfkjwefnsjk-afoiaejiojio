//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_SPEED 10.0
#define MAX_ANGLE_SPEED 1.0
#define WHEEL_BASE 0.2
#define WHEEL_RADIUS 0.03
#define ROBOT_RADIUS 0.1

typedef struct {
    double x, y, theta;
} Vector;

void move(Vector* robot, double v, double w) {
    robot->x += v * cos(robot->theta);
    robot->y += v * sin(robot->theta);
    robot->theta += w;
}

double distance(Vector a, Vector b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double angle_diff(double a, double b) {
    double diff = b - a;
    if (diff < -PI) {
        diff += 2 * PI;
    } else if (diff > PI) {
        diff -= 2 * PI;
    }
    return diff;
}

int main() {
    Vector robot;
    robot.x = 0;
    robot.y = 0;
    robot.theta = 0;

    double goal_x = 5;
    double goal_y = 5;

    while (distance(robot, (Vector){goal_x, goal_y, 0}) > 0.1) {
        double angle_to_goal = atan2(goal_y - robot.y, goal_x - robot.x);
        double angle_error = angle_diff(angle_to_goal, robot.theta);

        double v = MAX_SPEED;
        double w = MAX_ANGLE_SPEED * angle_error;

        move(&robot, v, w);

        printf("Robot position: (%.2f, %.2f, %.2f)\n", robot.x, robot.y, robot.theta * 180 / PI);
        printf("Goal position: (%.2f, %.2f, 0)\n", goal_x, goal_y);
        printf("Angle to goal: %.2f\n", angle_to_goal * 180 / PI);
        printf("Angle error: %.2f\n", angle_error * 180 / PI);
        printf("\n");
    }

    printf("Robot reached goal!\n");

    return 0;
}