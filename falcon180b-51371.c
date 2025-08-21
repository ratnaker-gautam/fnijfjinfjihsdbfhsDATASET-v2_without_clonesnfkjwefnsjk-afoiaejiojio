//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the robot's position and orientation
struct Robot {
    double x;
    double y;
    double theta;
};

// Define the robot's movement functions
void moveForward(struct Robot* robot, double distance) {
    double dx = distance * cos(robot->theta);
    double dy = distance * sin(robot->theta);
    robot->x += dx;
    robot->y += dy;
}

void turnLeft(struct Robot* robot, double angle) {
    robot->theta -= angle;
}

void turnRight(struct Robot* robot, double angle) {
    robot->theta += angle;
}

// Define the robot's sensor functions
double getDistance(struct Robot* robot, double x, double y) {
    double dx = x - robot->x;
    double dy = y - robot->y;
    return sqrt(dx*dx + dy*dy);
}

double getAngle(struct Robot* robot, double x, double y) {
    double dx = x - robot->x;
    double dy = y - robot->y;
    double angle = atan2(dy, dx);
    return fmod(angle + PI, 2*PI) - PI;
}

// Define the robot's control functions
void followWall(struct Robot* robot, double wallDistance, double wallAngle) {
    double distance = getDistance(robot, 0, 0);
    double angle = getAngle(robot, 0, 0);
    if (distance < wallDistance) {
        turnLeft(robot, wallAngle);
    } else if (distance > wallDistance) {
        turnRight(robot, wallAngle);
    } else {
        moveForward(robot, 0.1);
    }
}

void avoidObstacle(struct Robot* robot, double obstacleDistance) {
    double distance = getDistance(robot, 0, 0);
    if (distance < obstacleDistance) {
        turnLeft(robot, PI/2);
    } else {
        moveForward(robot, 0.1);
    }
}

int main() {
    struct Robot robot;
    robot.x = 0;
    robot.y = 0;
    robot.theta = 0;

    double wallDistance = 0.5;
    double wallAngle = -PI/4;

    double obstacleDistance = 1.0;

    while(1) {
        followWall(&robot, wallDistance, wallAngle);
        avoidObstacle(&robot, obstacleDistance);
    }

    return 0;
}