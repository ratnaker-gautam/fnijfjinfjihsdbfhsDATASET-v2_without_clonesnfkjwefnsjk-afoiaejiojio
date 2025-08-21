//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of the robot
typedef struct {
    double x, y, z;
    double theta, phi, psi;
} Robot;

// Define the functions for the robot movement
void moveForward(Robot *robot, double distance) {
    double dx = distance * cos(robot->theta);
    double dy = distance * sin(robot->theta);
    robot->x += dx;
    robot->y += dy;
}

void turnLeft(Robot *robot, double angle) {
    robot->theta -= angle;
}

void turnRight(Robot *robot, double angle) {
    robot->theta += angle;
}

void moveUp(Robot *robot, double distance) {
    double dz = distance * sin(robot->phi);
    robot->z += dz;
}

void moveDown(Robot *robot, double distance) {
    double dz = distance * sin(robot->phi);
    robot->z -= dz;
}

int main() {
    Robot robot;

    robot.x = 0;
    robot.y = 0;
    robot.z = 0;
    robot.theta = 0;
    robot.phi = 0;
    robot.psi = 0;

    // Test the movement functions
    moveForward(&robot, 5.0);
    turnLeft(&robot, 90.0);
    moveUp(&robot, 3.0);
    turnRight(&robot, 45.0);
    moveDown(&robot, 2.0);

    return 0;
}