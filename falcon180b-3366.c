//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define DEG_TO_RAD 0.01745329251994329577

// Struct to hold robot position and orientation
typedef struct {
    double x, y, theta;
} Robot;

// Function to initialize the robot at a given position and orientation
void initRobot(Robot *robot, double x, double y, double theta) {
    robot->x = x;
    robot->y = y;
    robot->theta = theta;
}

// Function to move the robot forward by a given distance
void moveForward(Robot *robot, double distance) {
    double dx = distance * cos(robot->theta);
    double dy = distance * sin(robot->theta);
    robot->x += dx;
    robot->y += dy;
}

// Function to turn the robot left by a given angle
void turnLeft(Robot *robot, double angle) {
    robot->theta -= angle;
}

// Function to turn the robot right by a given angle
void turnRight(Robot *robot, double angle) {
    robot->theta += angle;
}

// Function to print the current robot position and orientation
void printRobotPosition(Robot robot) {
    printf("Robot position: (%.2f, %.2f), orientation: %.2f degrees\n", robot.x, robot.y, robot.theta * 180 / PI);
}

int main() {
    // Initialize the robot
    Robot robot;
    initRobot(&robot, 0, 0, 0);

    // Move the robot forward 5 meters
    moveForward(&robot, 5);
    printRobotPosition(robot);

    // Turn the robot left by 90 degrees
    turnLeft(&robot, 90);
    printRobotPosition(robot);

    // Move the robot forward 10 meters
    moveForward(&robot, 10);
    printRobotPosition(robot);

    // Turn the robot right by 180 degrees
    turnRight(&robot, 180);
    printRobotPosition(robot);

    // Move the robot forward 5 meters
    moveForward(&robot, 5);
    printRobotPosition(robot);

    return 0;
}