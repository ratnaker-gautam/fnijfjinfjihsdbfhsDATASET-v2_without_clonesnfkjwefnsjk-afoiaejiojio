//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the robot's position and orientation
typedef struct {
    double x;
    double y;
    double theta;
} Robot;

// Define the robot's movement parameters
typedef struct {
    double vmax; // maximum linear velocity
    double wmax; // maximum angular velocity
} RobotParams;

// Define the robot's movement functions
void setRobotParams(RobotParams* params, double vmax, double wmax) {
    params->vmax = vmax;
    params->wmax = wmax;
}

void setRobotPose(Robot* robot, double x, double y, double theta) {
    robot->x = x;
    robot->y = y;
    robot->theta = theta;
}

void moveRobot(Robot* robot, RobotParams* params, double v, double w) {
    double vx = v * cos(robot->theta);
    double vy = v * sin(robot->theta);
    double wx = w * sin(robot->theta);
    double wy = w * cos(robot->theta);

    if (vx > params->vmax) vx = params->vmax;
    if (vy > params->vmax) vy = params->vmax;
    if (wx > params->wmax) wx = params->wmax;
    if (wy > params->wmax) wy = params->wmax;

    robot->x += vx * params->vmax / v;
    robot->y += vy * params->vmax / v;
    robot->theta += wx * params->wmax / w;
}

// Define the robot's path planning functions
void planPath(Robot* robot, RobotParams* params, double x, double y, double theta) {
    double dx = x - robot->x;
    double dy = y - robot->y;
    double dt = atan2(dy, dx);

    double v = sqrt(pow(params->vmax, 2) + pow(params->wmax, 2));
    double t = sqrt(pow(dx, 2) + pow(dy, 2)) / v;

    double vx = dx / t;
    double vy = dy / t;
    double wx = dt / t;
    double wy = 0.0;

    moveRobot(robot, params, vx, wx);
}

int main() {
    srand(time(NULL));

    RobotParams params;
    setRobotParams(&params, 0.5, 1.0);

    Robot robot;
    setRobotPose(&robot, 0.0, 0.0, 0.0);

    double x = rand() % 10;
    double y = rand() % 10;
    double theta = rand() % 360;

    planPath(&robot, &params, x, y, theta);

    printf("Robot position: (%f, %f)\n", robot.x, robot.y);
    printf("Robot orientation: %f degrees\n", robot.theta * 180 / PI);

    return 0;
}