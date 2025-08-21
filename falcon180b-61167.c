//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define robot structure
typedef struct {
    double x;
    double y;
    double theta;
} Robot;

// Function to initialize robot position
void initRobot(Robot *robot) {
    robot->x = 0;
    robot->y = 0;
    robot->theta = 0;
}

// Function to move robot forward
void moveForward(Robot *robot, double distance) {
    double deltaX = distance * cos(robot->theta);
    double deltaY = distance * sin(robot->theta);
    robot->x += deltaX;
    robot->y += deltaY;
}

// Function to turn robot left
void turnLeft(Robot *robot, double angle) {
    robot->theta -= angle;
}

// Function to turn robot right
void turnRight(Robot *robot, double angle) {
    robot->theta += angle;
}

// Function to print robot position
void printRobotPosition(Robot *robot) {
    printf("Robot position: (%.2f, %.2f, %f)\n", robot->x, robot->y, robot->theta);
}

int main() {
    // Initialize robot position
    Robot robot;
    initRobot(&robot);

    // Move robot forward 1 meter
    moveForward(&robot, 1);

    // Turn robot left by 90 degrees
    turnLeft(&robot, M_PI / 2);

    // Move robot forward 2 meters
    moveForward(&robot, 2);

    // Turn robot right by 45 degrees
    turnRight(&robot, M_PI / 4);

    // Move robot forward 3 meters
    moveForward(&robot, 3);

    // Print robot position
    printRobotPosition(&robot);

    return 0;
}