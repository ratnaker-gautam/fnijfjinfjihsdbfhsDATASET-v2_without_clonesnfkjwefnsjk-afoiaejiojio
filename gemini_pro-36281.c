//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
    double theta;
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

void print_robot_position() {
    printf("Robot position: (%f, %f, %f)\n", robot.x, robot.y, robot.theta);
}

int main() {
    // Initialize the robot
    robot.x = 0.0;
    robot.y = 0.0;
    robot.theta = 0.0;

    // Move the robot forward
    move_forward(10.0);

    // Turn the robot left
    turn_left(M_PI / 2.0);

    // Move the robot forward again
    move_forward(10.0);

    // Turn the robot right
    turn_right(M_PI / 2.0);

    // Move the robot forward a third time
    move_forward(10.0);

    // Print the robot's position
    print_robot_position();

    return 0;
}