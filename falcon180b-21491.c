//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265359

// Define the robot's speed and turning radius
#define SPEED 0.5
#define TURN_RADIUS 0.1

// Define the robot's position and orientation
struct Robot {
    double x;
    double y;
    double theta;
};

// Initialize the robot's position and orientation
void initRobot(struct Robot* robot) {
    robot->x = 0.0;
    robot->y = 0.0;
    robot->theta = 0.0;
}

// Move the robot forward by a given distance
void moveForward(struct Robot* robot, double distance) {
    double dx = cos(robot->theta) * distance;
    double dy = sin(robot->theta) * distance;
    robot->x += dx;
    robot->y += dy;
}

// Turn the robot left or right by a given angle
void turn(struct Robot* robot, double angle) {
    robot->theta += angle;
}

// Print the robot's current position and orientation
void printRobot(struct Robot* robot) {
    printf("Robot is at (%lf, %lf) with orientation %lf\n", robot->x, robot->y, robot->theta);
}

// Main function to control the robot's movement
int main() {
    // Initialize the robot's position and orientation
    struct Robot robot;
    initRobot(&robot);

    // Move the robot forward
    moveForward(&robot, 1.0);

    // Turn the robot left
    turn(&robot, -PI/2);

    // Move the robot forward again
    moveForward(&robot, 2.0);

    // Turn the robot right
    turn(&robot, PI/2);

    // Move the robot forward again
    moveForward(&robot, 3.0);

    // Print the robot's final position and orientation
    printRobot(&robot);

    return 0;
}