//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double theta;
} Robot;

void move(Robot* robot, double v, double w) {
    double dt = 0.01;
    double dx = v * cos(robot->theta) * dt;
    double dy = v * sin(robot->theta) * dt;
    double dtheta = w * dt;

    robot->x += dx;
    robot->y += dy;
    robot->theta += dtheta;
}

void turn(Robot* robot, double w) {
    double dt = 0.01;
    double dtheta = w * dt;

    robot->theta += dtheta;
}

void sense(Robot* robot, double* readings) {
    double dx = robot->x - 0;
    double dy = robot->y - 0;
    double dist = sqrt(dx*dx + dy*dy);
    double angle = atan2(dy, dx);

    if (angle < 0) {
        angle += 2*PI;
    }

    readings[0] = dist;
    readings[1] = angle;
}

int main() {
    srand(time(0));

    Robot robot;
    robot.x = 0;
    robot.y = 0;
    robot.theta = 0;

    double v = 1.0;
    double w = 0.1;

    while (1) {
        double readings[2];
        sense(&robot, readings);

        double dist = readings[0];
        double angle = readings[1];

        if (dist < 10) {
            printf("Obstacle detected at (%f, %f)\n", robot.x, robot.y);
            break;
        }

        move(&robot, v, w);
        turn(&robot, w);

        printf("Robot is at (%f, %f), heading %f\n", robot.x, robot.y, robot.theta);
    }

    return 0;
}