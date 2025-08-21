//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double theta;
} RobotState;

RobotState robot_state;

void move_forward(double distance) {
    robot_state.x += distance * cos(robot_state.theta);
    robot_state.y += distance * sin(robot_state.theta);
}

void turn_left(double angle) {
    robot_state.theta += angle;
    robot_state.theta = fmod(robot_state.theta, 2 * PI);
}

void turn_right(double angle) {
    robot_state.theta -= angle;
    robot_state.theta = fmod(robot_state.theta, 2 * PI);
}

int main() {
    // Initialize the robot state
    robot_state.x = 0.0;
    robot_state.y = 0.0;
    robot_state.theta = 0.0;

    // Move the robot forward by 10 units
    move_forward(10.0);

    // Turn the robot left by 90 degrees
    turn_left(PI / 2);

    // Move the robot forward by 10 units
    move_forward(10.0);

    // Turn the robot right by 90 degrees
    turn_right(PI / 2);

    // Move the robot forward by 10 units
    move_forward(10.0);

    // Print the final robot state
    printf("Robot state: (%f, %f, %f)\n", robot_state.x, robot_state.y, robot_state.theta);

    return 0;
}