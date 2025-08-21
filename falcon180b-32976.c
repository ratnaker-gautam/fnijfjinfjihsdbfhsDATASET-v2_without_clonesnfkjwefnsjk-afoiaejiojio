//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure for the robot
typedef struct {
    double x, y, theta;
} Robot;

// Define the functions for the robot
void move(Robot *robot, double distance) {
    double dx = cos(robot->theta) * distance;
    double dy = sin(robot->theta) * distance;
    robot->x += dx;
    robot->y += dy;
}

void turn(Robot *robot, double angle) {
    robot->theta += angle;
    while (robot->theta < 0) {
        robot->theta += 2 * PI;
    }
    while (robot->theta > 2 * PI) {
        robot->theta -= 2 * PI;
    }
}

// Define the main function
int main() {
    // Initialize the robot
    Robot robot = {0, 0, 0};

    // Define the path for the robot
    double path[][3] = {{0, 0, 0}, {10, 0, 0}, {10, 10, 0}, {0, 10, 0}, {0, 0, 0}};
    int path_length = sizeof(path) / sizeof(path[0]);

    // Move the robot along the path
    for (int i = 0; i < path_length; i++) {
        move(&robot, path[i][2]);
    }

    // Turn the robot to face the starting point
    turn(&robot, (2 * PI) - robot.theta);

    // Move the robot back to the starting point
    move(&robot, path[0][2]);

    // Print the final position of the robot
    printf("Final position: (%lf, %lf, %lf)\n", robot.x, robot.y, robot.theta);

    return 0;
}