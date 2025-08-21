//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of a robot
typedef struct {
    double x, y, theta;
} Robot;

// Define the function prototypes
void forward(Robot* robot, double distance);
void backward(Robot* robot, double distance);
void turnLeft(Robot* robot, double angle);
void turnRight(Robot* robot, double angle);
void move(Robot* robot, double distance, double angle);

// Define the main function
int main() {
    Robot robot;
    robot.x = 0;
    robot.y = 0;
    robot.theta = 0;

    // Move the robot forward by 5 meters
    forward(&robot, 5);

    // Turn the robot left by 90 degrees
    turnLeft(&robot, 90);

    // Move the robot backward by 10 meters
    backward(&robot, 10);

    // Turn the robot right by 180 degrees
    turnRight(&robot, 180);

    // Move the robot forward by 15 meters
    move(&robot, 15, 0);

    return 0;
}

// Define the implementation of the functions
void forward(Robot* robot, double distance) {
    robot->x += cos(robot->theta) * distance;
    robot->y += sin(robot->theta) * distance;
}

void backward(Robot* robot, double distance) {
    robot->x -= cos(robot->theta) * distance;
    robot->y -= sin(robot->theta) * distance;
}

void turnLeft(Robot* robot, double angle) {
    robot->theta -= angle;
    if (robot->theta < 0) {
        robot->theta += 2 * PI;
    }
}

void turnRight(Robot* robot, double angle) {
    robot->theta += angle;
    if (robot->theta > 2 * PI) {
        robot->theta -= 2 * PI;
    }
}

void move(Robot* robot, double distance, double angle) {
    double turnDistance = distance * tan(angle * PI / 180);
    double straightDistance = distance - turnDistance;

    forward(robot, straightDistance);
    turnLeft(robot, angle);
    forward(robot, turnDistance);
}