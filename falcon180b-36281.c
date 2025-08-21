//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define DEG_TO_RAD 0.01745329252
#define RAD_TO_DEG 57.29577951308232087680

// Define the structure of a robot
typedef struct {
    double x;
    double y;
    double theta;
    double v;
    double w;
} Robot;

// Initialize the robot
void initRobot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->theta = 0;
    robot->v = 0;
    robot->w = 0;
}

// Move the robot forward
void moveForward(Robot* robot, double distance) {
    double dx = cos(robot->theta) * distance;
    double dy = sin(robot->theta) * distance;
    robot->x += dx;
    robot->y += dy;
    robot->theta += 90;
}

// Turn the robot left
void turnLeft(Robot* robot, double angle) {
    robot->theta -= angle;
}

// Turn the robot right
void turnRight(Robot* robot, double angle) {
    robot->theta += angle;
}

// Print the current position of the robot
void printRobotPosition(Robot* robot) {
    printf("Position: (%lf, %lf)\n", robot->x, robot->y);
}

int main() {
    // Initialize the robot
    Robot robot;
    initRobot(&robot);

    // Move the robot forward
    moveForward(&robot, 100);

    // Turn the robot left
    turnLeft(&robot, 90);

    // Move the robot forward again
    moveForward(&robot, 200);

    // Print the current position of the robot
    printRobotPosition(&robot);

    return 0;
}