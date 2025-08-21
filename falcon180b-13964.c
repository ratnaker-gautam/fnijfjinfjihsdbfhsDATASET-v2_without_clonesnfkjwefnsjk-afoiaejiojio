//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WHEEL_DISTANCE 0.22
#define WHEEL_RADIUS 0.03

// Structure for robot's position and orientation
typedef struct {
    double x, y, theta;
} Robot;

// Function to initialize robot's position and orientation
void initRobot(Robot *robot) {
    robot->x = 0;
    robot->y = 0;
    robot->theta = 0;
}

// Function to move robot forward by given distance
void moveForward(Robot *robot, double distance) {
    double deltaX = distance * cos(robot->theta);
    double deltaY = distance * sin(robot->theta);
    robot->x += deltaX;
    robot->y += deltaY;
}

// Function to turn robot left by given angle
void turnLeft(Robot *robot, double angle) {
    robot->theta -= angle;
}

// Function to turn robot right by given angle
void turnRight(Robot *robot, double angle) {
    robot->theta += angle;
}

// Function to print robot's position and orientation
void printRobot(Robot robot) {
    printf("Robot is at (%lf, %lf) with orientation %lf\n", robot.x, robot.y, robot.theta);
}

int main() {
    Robot myRobot;
    initRobot(&myRobot);
    moveForward(&myRobot, 1.0);
    turnLeft(&myRobot, PI/2);
    moveForward(&myRobot, 1.0);
    turnRight(&myRobot, PI/2);
    moveForward(&myRobot, 1.0);
    turnLeft(&myRobot, PI/2);
    moveForward(&myRobot, 1.0);
    turnRight(&myRobot, PI/2);
    moveForward(&myRobot, 1.0);
    printRobot(myRobot);
    return 0;
}