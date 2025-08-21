//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define PI 3.14159265358979323846

// Struct to hold robot position and orientation
typedef struct {
    double x;
    double y;
    double theta;
} robot_t;

// Function to initialize robot position and orientation
void init_robot(robot_t* robot) {
    robot->x = 0.0;
    robot->y = 0.0;
    robot->theta = 0.0;
}

// Function to move robot forward by a given distance
void move_forward(robot_t* robot, double distance) {
    double dx = distance * cos(robot->theta);
    double dy = distance * sin(robot->theta);
    robot->x += dx;
    robot->y += dy;
}

// Function to turn robot left by a given angle
void turn_left(robot_t* robot, double angle) {
    robot->theta -= angle;
}

// Function to turn robot right by a given angle
void turn_right(robot_t* robot, double angle) {
    robot->theta += angle;
}

int main() {
    robot_t robot;
    init_robot(&robot);

    // Move robot forward 5 meters
    move_forward(&robot, 5.0);

    // Turn robot left 90 degrees
    turn_left(&robot, PI/2);

    // Move robot forward 3 meters
    move_forward(&robot, 3.0);

    // Turn robot right 180 degrees
    turn_right(&robot, PI);

    // Move robot forward 2 meters
    move_forward(&robot, 2.0);

    // Print final robot position and orientation
    printf("Final robot position: (%.2f, %.2f)\n", robot.x, robot.y);
    printf("Final robot orientation: %.2f degrees\n", robot.theta);

    return 0;
}