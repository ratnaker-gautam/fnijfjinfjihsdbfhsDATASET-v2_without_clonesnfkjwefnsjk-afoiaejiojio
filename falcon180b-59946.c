//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of a robot
typedef struct {
    double x, y, theta;
    double v, w;
} Robot;

// Initialize a robot at the origin
void initRobot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->theta = 0;
    robot->v = 0;
    robot->w = 0;
}

// Move the robot forward by a given distance
void moveForward(Robot* robot, double distance) {
    robot->x += cos(robot->theta) * distance;
    robot->y += sin(robot->theta) * distance;
}

// Turn the robot left by a given angle
void turnLeft(Robot* robot, double angle) {
    robot->theta -= angle;
}

// Turn the robot right by a given angle
void turnRight(Robot* robot, double angle) {
    robot->theta += angle;
}

// Move the robot in a circular path with a given radius and angle
void moveCircular(Robot* robot, double radius, double angle) {
    double dx = cos(robot->theta) * radius;
    double dy = sin(robot->theta) * radius;
    robot->x += dx;
    robot->y += dy;
    robot->theta += angle;
}

// Move the robot in a spiral path with a given radius and angle
void moveSpiral(Robot* robot, double radius, double angle) {
    double dx = cos(robot->theta) * radius;
    double dy = sin(robot->theta) * radius;
    robot->x += dx;
    robot->y += dy;
    robot->theta += angle;
    robot->v += 0.1;
    robot->w += 0.1;
}

int main() {
    // Initialize the robot
    Robot robot;
    initRobot(&robot);

    // Move the robot forward
    moveForward(&robot, 100);

    // Turn the robot left
    turnLeft(&robot, 90);

    // Move the robot in a circular path
    moveCircular(&robot, 50, 180);

    // Move the robot in a spiral path
    moveSpiral(&robot, 25, 360);

    // Print the final position of the robot
    printf("Final position of the robot: (%.2f, %.2f)\n", robot.x, robot.y);

    return 0;
}