//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define PI 3.14159265

// Robot structure
typedef struct {
    double x;
    double y;
    double theta;
} Robot;

// Function to initialize the robot
void initRobot(Robot *robot) {
    robot->x = 0.0;
    robot->y = 0.0;
    robot->theta = 0.0;
}

// Function to move the robot forward
void moveForward(Robot *robot, double distance) {
    robot->x += distance * cos(robot->theta);
    robot->y += distance * sin(robot->theta);
}

// Function to turn the robot left
void turnLeft(Robot *robot, double angle) {
    robot->theta += angle;
}

// Function to turn the robot right
void turnRight(Robot *robot, double angle) {
    robot->theta -= angle;
}

// Function to print the robot's position
void printRobotPosition(Robot *robot) {
    printf("Robot position: (%f, %f, %f)\n", robot->x, robot->y, robot->theta);
}

// Main function
int main() {
    // Initialize the robot
    Robot robot;
    initRobot(&robot);

    // Move the robot forward
    moveForward(&robot, 10.0);

    // Turn the robot left
    turnLeft(&robot, PI / 2);

    // Move the robot forward
    moveForward(&robot, 10.0);

    // Turn the robot right
    turnRight(&robot, PI / 2);

    // Move the robot forward
    moveForward(&robot, 10.0);

    // Print the robot's position
    printRobotPosition(&robot);

    return 0;
}