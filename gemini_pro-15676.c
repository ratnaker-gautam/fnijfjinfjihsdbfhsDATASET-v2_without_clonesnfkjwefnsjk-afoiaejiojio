//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: introspective
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, theta;
} Robot;

Robot robot;

void move_forward(double distance) {
    robot.x += distance * cos(robot.theta);
    robot.y += distance * sin(robot.theta);
}

void turn_left(double angle) {
    robot.theta += angle;
}

void turn_right(double angle) {
    robot.theta -= angle;
}

void print_robot_state() {
    printf("Robot state:\n");
    printf("x: %.2f\n", robot.x);
    printf("y: %.2f\n", robot.y);
    printf("theta: %.2f\n", robot.theta);
}

int main() {
    // Initialize the robot
    robot.x = 0.0;
    robot.y = 0.0;
    robot.theta = 0.0;

    // Move the robot forward
    move_forward(10.0);

    // Turn the robot left
    turn_left(PI / 2);

    // Move the robot forward
    move_forward(10.0);

    // Turn the robot right
    turn_right(PI / 2);

    // Print the robot's state
    print_robot_state();

    return 0;
}