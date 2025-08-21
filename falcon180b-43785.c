//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of the robot
typedef struct {
    double x, y, theta; // Position and orientation
} Robot;

// Initialize the robot at the origin with zero orientation
void init_robot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->theta = 0;
}

// Move the robot forward by the given distance
void move_forward(Robot* robot, double distance) {
    double dx = distance * cos(robot->theta);
    double dy = distance * sin(robot->theta);
    robot->x += dx;
    robot->y += dy;
}

// Turn the robot left by the given angle
void turn_left(Robot* robot, double angle) {
    robot->theta -= angle;
}

// Turn the robot right by the given angle
void turn_right(Robot* robot, double angle) {
    robot->theta += angle;
}

// Print the current position and orientation of the robot
void print_robot(Robot* robot) {
    printf("Robot is at (%f, %f) facing %f degrees.\n", robot->x, robot->y, robot->theta * 180 / PI);
}

// Main function to control the robot's movement
int main() {
    // Initialize the robot at the origin with zero orientation
    Robot robot;
    init_robot(&robot);

    // Move the robot forward 5 units
    move_forward(&robot, 5);
    print_robot(&robot);

    // Turn the robot left by 90 degrees
    turn_left(&robot, PI / 2);
    print_robot(&robot);

    // Move the robot forward another 5 units
    move_forward(&robot, 5);
    print_robot(&robot);

    // Turn the robot right by 90 degrees
    turn_right(&robot, PI / 2);
    print_robot(&robot);

    // Move the robot forward one more time
    move_forward(&robot, 5);
    print_robot(&robot);

    return 0;
}