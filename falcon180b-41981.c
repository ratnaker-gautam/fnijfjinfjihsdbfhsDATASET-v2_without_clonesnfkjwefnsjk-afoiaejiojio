//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of the robot
typedef struct {
    double x;
    double y;
    double theta;
    double vx;
    double vy;
    double vtheta;
} Robot;

// Initialize the robot
void init(Robot *robot, double x, double y, double theta) {
    robot->x = x;
    robot->y = y;
    robot->theta = theta;
    robot->vx = 0;
    robot->vy = 0;
    robot->vtheta = 0;
}

// Move the robot forward
void move_forward(Robot *robot, double distance) {
    double v = distance * 0.1; // Convert distance to velocity
    robot->vx = v * cos(robot->theta);
    robot->vy = v * sin(robot->theta);
    robot->vtheta = 0;
}

// Turn the robot left
void turn_left(Robot *robot, double angle) {
    robot->vtheta = angle * 0.1;
}

// Turn the robot right
void turn_right(Robot *robot, double angle) {
    robot->vtheta = -angle * 0.1;
}

// Update the position of the robot
void update(Robot *robot) {
    robot->x += robot->vx;
    robot->y += robot->vy;
    robot->theta += robot->vtheta;
}

// Print the current position of the robot
void print_position(Robot *robot) {
    printf("Robot position: x = %lf, y = %lf, theta = %lf\n", robot->x, robot->y, robot->theta);
}

// Main function
int main() {
    Robot robot;
    init(&robot, 0, 0, 0);
    move_forward(&robot, 10);
    turn_left(&robot, 90);
    update(&robot);
    print_position(&robot);
    turn_right(&robot, 90);
    update(&robot);
    print_position(&robot);
    return 0;
}