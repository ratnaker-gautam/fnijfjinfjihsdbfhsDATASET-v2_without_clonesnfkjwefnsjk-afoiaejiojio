//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of a robot
typedef struct Robot {
    double x, y, theta;
} Robot;

// Initialize the robot at the origin with zero heading
void initRobot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->theta = 0;
}

// Move the robot forward by the given distance
void moveForward(Robot* robot, double distance) {
    double deltaX = distance * cos(robot->theta);
    double deltaY = distance * sin(robot->theta);

    robot->x += deltaX;
    robot->y += deltaY;
}

// Turn the robot left by the given angle
void turnLeft(Robot* robot, double angle) {
    robot->theta -= angle;
}

// Turn the robot right by the given angle
void turnRight(Robot* robot, double angle) {
    robot->theta += angle;
}

// Print the current position and heading of the robot
void printRobot(Robot* robot) {
    printf("Robot is at (%lf, %lf) with heading %lf\n", robot->x, robot->y, robot->theta);
}

// Main function to control the robot's movement
int main() {
    Robot robot;

    // Initialize the robot
    initRobot(&robot);

    // Move forward 5 meters
    moveForward(&robot, 5);

    // Turn left by 90 degrees
    turnLeft(&robot, PI / 2);

    // Move forward 3 meters
    moveForward(&robot, 3);

    // Turn right by 45 degrees
    turnRight(&robot, PI / 4);

    // Move forward 2 meters
    moveForward(&robot, 2);

    // Print the final position and heading of the robot
    printRobot(&robot);

    return 0;
}