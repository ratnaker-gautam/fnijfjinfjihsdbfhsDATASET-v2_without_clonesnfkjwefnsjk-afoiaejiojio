//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define robot structure
typedef struct {
    double x;
    double y;
    double theta;
    double v;
    double w;
} Robot;

// Initialize robot position and velocity
void initRobot(Robot* robot, double x, double y, double theta) {
    robot->x = x;
    robot->y = y;
    robot->theta = theta;
    robot->v = 0;
    robot->w = 0;
}

// Move robot forward
void moveForward(Robot* robot, double distance) {
    double v = robot->v;
    double w = robot->w;
    double dt = 0.1; // Time step
    double dx = v * cos(robot->theta) * dt;
    double dy = v * sin(robot->theta) * dt;
    double dtheta = w * dt;
    robot->x += dx;
    robot->y += dy;
    robot->theta += dtheta;
}

// Turn robot left
void turnLeft(Robot* robot, double angle) {
    double w = robot->w;
    double dt = 0.1; // Time step
    double dtheta = w * angle * dt;
    robot->theta -= dtheta;
}

// Turn robot right
void turnRight(Robot* robot, double angle) {
    double w = robot->w;
    double dt = 0.1; // Time step
    double dtheta = w * angle * dt;
    robot->theta += dtheta;
}

// Main function
int main() {
    Robot robot;
    initRobot(&robot, 0, 0, 0);

    // Move forward 2 meters
    moveForward(&robot, 2);

    // Turn left 90 degrees
    turnLeft(&robot, PI / 2);

    // Move forward 1 meter
    moveForward(&robot, 1);

    // Turn right 180 degrees
    turnRight(&robot, PI);

    // Move forward 3 meters
    moveForward(&robot, 3);

    return 0;
}