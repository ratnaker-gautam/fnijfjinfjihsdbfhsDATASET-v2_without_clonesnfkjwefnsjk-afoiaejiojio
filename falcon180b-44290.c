//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of a robot
typedef struct {
    double x, y, theta;
} Robot;

// Define the function to move the robot forward
void move_forward(Robot* robot, double distance) {
    double dx = cos(robot->theta) * distance;
    double dy = sin(robot->theta) * distance;
    robot->x += dx;
    robot->y += dy;
}

// Define the function to turn the robot left
void turn_left(Robot* robot, double angle) {
    robot->theta -= angle;
}

// Define the function to turn the robot right
void turn_right(Robot* robot, double angle) {
    robot->theta += angle;
}

// Define the main function to control the movement of the robot
int main() {
    Robot robot;
    robot.x = 0;
    robot.y = 0;
    robot.theta = 0;

    // Move the robot forward 100 units
    move_forward(&robot, 100);

    // Turn the robot left 90 degrees
    turn_left(&robot, 90);

    // Move the robot forward 50 units
    move_forward(&robot, 50);

    // Turn the robot right 45 degrees
    turn_right(&robot, 45);

    // Move the robot forward 25 units
    move_forward(&robot, 25);

    // Print the final position of the robot
    printf("Final position: (%.2f, %.2f)\n", robot.x, robot.y);

    return 0;
}