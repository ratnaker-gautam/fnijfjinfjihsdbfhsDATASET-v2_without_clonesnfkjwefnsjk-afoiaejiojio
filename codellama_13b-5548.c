//Code Llama-13B DATASET v1.0 Category: Robot movement control ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

// Global variables
int x = 0;
int y = 0;
int direction = 0;

// Function to move the robot
void move_robot() {
    switch (direction) {
        case 0: // north
            y++;
            break;
        case 1: // south
            y--;
            break;
        case 2: // east
            x++;
            break;
        case 3: // west
            x--;
            break;
    }
}

// Function to turn the robot
void turn_robot(int degrees) {
    direction = (direction + degrees) % 4;
}

// Main program
int main() {
    // Initialize the robot
    x = 0;
    y = 0;
    direction = 0;

    // Loop until the user presses Ctrl+C
    while (1) {
        // Move the robot
        move_robot();

        // Turn the robot
        turn_robot(rand() % 360);

        // Print the robot's position
        printf("Robot at (%d, %d) facing %s\n", x, y, (direction == 0) ? "north" : (direction == 1) ? "south" : (direction == 2) ? "east" : "west");

        // Sleep for a short period of time
        usleep(100000);
    }

    return 0;
}