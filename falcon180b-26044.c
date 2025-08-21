//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <limits.h>

#define PI 3.14159265358979323846

// Define the structure of a robot
typedef struct {
    double x, y; // position
    double theta; // orientation
} Robot;

// Initialize the robot to the origin with zero orientation
void initRobot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->theta = 0;
}

// Move the robot forward by the given distance
void moveForward(Robot* robot, double distance) {
    double dx = distance * cos(robot->theta);
    double dy = distance * sin(robot->theta);
    robot->x += dx;
    robot->y += dy;
}

// Turn the robot left by the given angle
void turnLeft(Robot* robot, double angle) {
    robot->theta -= angle;
}

// Turn the robot right by the given angle
void turnRight(Robot* robot, double angle) {
    robot->theta += angle;
}

// Print the current position and orientation of the robot
void printRobot(Robot* robot) {
    printf("Position: (%.2f, %.2f)\n", robot->x, robot->y);
    printf("Orientation: %.2f\n", robot->theta);
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize the robot
    Robot robot;
    initRobot(&robot);

    // Move the robot forward 10 units
    moveForward(&robot, 10);

    // Turn the robot left by 90 degrees
    turnLeft(&robot, 90);

    // Move the robot forward 5 units
    moveForward(&robot, 5);

    // Turn the robot right by 45 degrees
    turnRight(&robot, 45);

    // Move the robot forward 2 units
    moveForward(&robot, 2);

    // Print the final position and orientation of the robot
    printRobot(&robot);

    return 0;
}