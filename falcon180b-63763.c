//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: automated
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

// Define the functions to control the robot movement
void moveForward(Robot* robot, double distance) {
    double dx = cos(robot->theta) * distance;
    double dy = sin(robot->theta) * distance;
    robot->x += dx;
    robot->y += dy;
}

void turnLeft(Robot* robot, double angle) {
    robot->theta -= angle;
}

void turnRight(Robot* robot, double angle) {
    robot->theta += angle;
}

// Define the main function to control the robot movement
int main() {
    Robot robot;
    robot.x = 0;
    robot.y = 0;
    robot.theta = 0;

    double distance = 10;
    double angle = 90;

    // Move forward
    moveForward(&robot, distance);
    printf("Robot moved forward %lf units.\n", distance);

    // Turn left
    turnLeft(&robot, angle);
    printf("Robot turned left %lf degrees.\n", angle);

    // Turn right
    turnRight(&robot, angle);
    printf("Robot turned right %lf degrees.\n", angle);

    return 0;
}