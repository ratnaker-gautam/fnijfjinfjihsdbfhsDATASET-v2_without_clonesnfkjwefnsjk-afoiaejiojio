//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of the robot
typedef struct {
    double x, y, theta;
    double v, w;
} Robot;

// Initialize the robot at the origin with zero velocity
void initRobot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->theta = 0;
    robot->v = 0;
    robot->w = 0;
}

// Move the robot forward by a given distance
void moveForward(Robot* robot, double distance) {
    double v = robot->v;
    double w = robot->w;
    double dt = 0.1; // Time step
    for (int i = 0; i < 10; i++) {
        robot->x += v * cos(robot->theta) * dt;
        robot->y += v * sin(robot->theta) * dt;
        robot->theta += w * dt;
    }
    robot->v = v;
    robot->w = w;
}

// Turn the robot left by a given angle
void turnLeft(Robot* robot, double angle) {
    robot->theta -= angle;
}

// Turn the robot right by a given angle
void turnRight(Robot* robot, double angle) {
    robot->theta += angle;
}

// Main function to control the robot's movement
int main() {
    Robot robot;
    initRobot(&robot);

    // Move the robot forward by 1 meter
    moveForward(&robot, 1.0);

    // Turn the robot left by 90 degrees
    turnLeft(&robot, PI/2);

    // Move the robot forward by another meter
    moveForward(&robot, 1.0);

    // Turn the robot right by 90 degrees
    turnRight(&robot, PI/2);

    // Move the robot forward by another meter
    moveForward(&robot, 1.0);

    // Print the final position of the robot
    printf("Final position: (%lf, %lf)\n", robot.x, robot.y);

    return 0;
}