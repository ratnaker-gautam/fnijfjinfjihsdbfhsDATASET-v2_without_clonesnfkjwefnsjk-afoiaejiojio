//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of a robot
typedef struct {
    double x;
    double y;
    double theta;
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

// Main function to control the robot's movement
int main() {
    Robot robot;
    initRobot(&robot);

    // Move forward 5 meters
    moveForward(&robot, 5);

    // Turn left 90 degrees
    turnLeft(&robot, PI / 2);

    // Move forward 10 meters
    moveForward(&robot, 10);

    // Turn right 180 degrees
    turnRight(&robot, PI);

    // Move forward 5 meters
    moveForward(&robot, 5);

    // Turn left 90 degrees
    turnLeft(&robot, PI / 2);

    // Move forward 10 meters
    moveForward(&robot, 10);

    // Turn right 180 degrees
    turnRight(&robot, PI);

    // Move forward 5 meters
    moveForward(&robot, 5);

    return 0;
}