//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Robot structure
typedef struct {
    double x;
    double y;
    double theta;
} Robot;

// Function to initialize robot position
void initRobot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->theta = 0;
}

// Function to move robot forward
void moveForward(Robot* robot, double distance) {
    double dx = distance * cos(robot->theta);
    double dy = distance * sin(robot->theta);
    robot->x += dx;
    robot->y += dy;
}

// Function to turn robot left
void turnLeft(Robot* robot, double angle) {
    robot->theta -= angle;
}

// Function to turn robot right
void turnRight(Robot* robot, double angle) {
    robot->theta += angle;
}

// Function to get robot position
void getRobotPosition(Robot* robot, double* x, double* y, double* theta) {
    *x = robot->x;
    *y = robot->y;
    *theta = robot->theta;
}

// Function to print robot position
void printRobotPosition(Robot* robot) {
    printf("Robot position: (%.2f, %.2f, %.2f)\n", robot->x, robot->y, robot->theta);
}

// Function to calculate distance between two points
double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

int main() {
    Robot robot;
    initRobot(&robot);

    // Move robot forward 1 meter
    moveForward(&robot, 1);
    printRobotPosition(&robot);

    // Turn robot left 90 degrees
    turnLeft(&robot, PI / 2);
    printRobotPosition(&robot);

    // Move robot forward 2 meters
    moveForward(&robot, 2);
    printRobotPosition(&robot);

    // Turn robot right 90 degrees
    turnRight(&robot, PI / 2);
    printRobotPosition(&robot);

    // Move robot forward 3 meters
    moveForward(&robot, 3);
    printRobotPosition(&robot);

    return 0;
}