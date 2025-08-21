//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables for robot position and orientation
int x, y, facing;

// Function to initialize the robot's position and orientation
void initializeRobot() {
    // Set the robot's initial position to (0, 0)
    x = 0;
    y = 0;

    // Set the robot's initial orientation to facing north (0)
    facing = 0;
}

// Function to move the robot forward one unit
void moveForward() {
    // Check if the robot is facing north
    if (facing == 0) {
        // If the robot is facing north, increment the y coordinate
        y++;
    }
    // Check if the robot is facing east
    else if (facing == 1) {
        // If the robot is facing east, increment the x coordinate
        x++;
    }
    // Check if the robot is facing south
    else if (facing == 2) {
        // If the robot is facing south, decrement the y coordinate
        y--;
    }
    // Check if the robot is facing west
    else if (facing == 3) {
        // If the robot is facing west, decrement the x coordinate
        x--;
    }
}

// Function to turn the robot left
void turnLeft() {
    // Decrement the facing variable
    facing--;

    // If the facing variable is less than 0, set it to 3 (west)
    if (facing < 0) {
        facing = 3;
    }
}

// Function to turn the robot right
void turnRight() {
    // Increment the facing variable
    facing++;

    // If the facing variable is greater than 3, set it to 0 (north)
    if (facing > 3) {
        facing = 0;
    }
}

// Function to print the robot's current position and orientation
void printRobot() {
    // Print the robot's position
    printf("Robot position: (%d, %d)\n", x, y);

    // Print the robot's orientation
    printf("Robot orientation: ");
    switch (facing) {
        case 0:
            printf("North\n");
            break;
        case 1:
            printf("East\n");
            break;
        case 2:
            printf("South\n");
            break;
        case 3:
            printf("West\n");
            break;
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the robot's position and orientation
    initializeRobot();

    // Generate a random sequence of movements
    for (int i = 0; i < 100; i++) {
        int movement = rand() % 4;

        switch (movement) {
            case 0:
                moveForward();
                break;
            case 1:
                turnLeft();
                break;
            case 2:
                turnRight();
                break;
            case 3:
                // Do nothing
                break;
        }
    }

    // Print the robot's final position and orientation
    printRobot();

    return 0;
}