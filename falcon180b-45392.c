//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the size of the robot's movement grid
#define GRID_SIZE 10

// Define the robot's initial position
#define ROBOT_X 0
#define ROBOT_Y 0

// Define the robot's movement speed
#define ROBOT_SPEED 1

// Define the maximum number of steps the robot can take
#define MAX_STEPS 100

int main() {
    // Initialize the robot's position
    int robot_x = ROBOT_X;
    int robot_y = ROBOT_Y;

    // Initialize the number of steps the robot has taken
    int steps_taken = 0;

    // Initialize the robot's movement direction
    int direction = 1;

    // Loop until the robot has taken the maximum number of steps
    while (steps_taken < MAX_STEPS) {
        // Print the current state of the robot
        printf("Robot is at position (%d, %d) facing %s\n", robot_x, robot_y, (direction == 1)? "up" : "down");

        // Move the robot in its current direction
        if (direction == 1) {
            robot_y++;
        } else {
            robot_y--;
        }
        robot_x += direction;

        // Check if the robot has hit a wall
        if (robot_x < 0 || robot_x >= GRID_SIZE || robot_y < 0 || robot_y >= GRID_SIZE) {
            // If so, change the robot's direction
            direction *= -1;
        }

        // Increment the number of steps the robot has taken
        steps_taken++;
    }

    return 0;
}