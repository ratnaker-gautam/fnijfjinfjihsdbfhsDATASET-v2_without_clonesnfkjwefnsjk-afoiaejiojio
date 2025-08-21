//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of a robot
typedef struct {
    double x;
    double y;
    double theta;
} Robot;

// Define the movement functions
void move_forward(Robot* robot, double distance) {
    double dx = cos(robot->theta) * distance;
    double dy = sin(robot->theta) * distance;
    robot->x += dx;
    robot->y += dy;
}

void turn_left(Robot* robot, double angle) {
    robot->theta -= angle;
}

void turn_right(Robot* robot, double angle) {
    robot->theta += angle;
}

// Define the main function
int main() {
    // Initialize the robot
    Robot robot = {0, 0, 0};

    // Define the movement commands
    double move_distances[] = {1.0, 0.5, 1.0};
    int num_movements = sizeof(move_distances) / sizeof(move_distances[0]);
    double turn_angles[] = {90.0, -90.0};
    int num_turns = sizeof(turn_angles) / sizeof(turn_angles[0]);

    // Move the robot
    for (int i = 0; i < num_movements; i++) {
        move_forward(&robot, move_distances[i]);
        printf("Moved %.2f units forward\n", move_distances[i]);
    }

    // Turn the robot
    for (int i = 0; i < num_turns; i++) {
        turn_left(&robot, turn_angles[i]);
        printf("Turned %.2f degrees left\n", turn_angles[i]);
    }

    // Print the final position of the robot
    printf("Final position: (%.2f, %.2f) facing %.2f degrees\n", robot.x, robot.y, robot.theta);

    return 0;
}