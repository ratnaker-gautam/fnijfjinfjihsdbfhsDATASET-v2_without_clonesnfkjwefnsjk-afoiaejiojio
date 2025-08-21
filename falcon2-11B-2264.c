//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: complete
#include <stdio.h>

// Define the dimensions of the robot's grid
#define ROWS 5
#define COLS 5

// Define the direction of the robot's movement
#define RIGHT 0
#define UP 1
#define LEFT 2
#define DOWN 3

// Define the starting position of the robot
int start[2] = {0, 0};

// Function to move the robot in a specific direction
void moveRobot(int direction, int row, int col) {
    // Check if the robot is still within the grid
    if (row < ROWS && col < COLS) {
        // Update the robot's position based on the direction
        switch (direction) {
            case RIGHT:
                col++;
                break;
            case UP:
                row++;
                break;
            case LEFT:
                col--;
                break;
            case DOWN:
                row--;
                break;
        }
    } else {
        // Robot has reached the edge of the grid, stop moving
        printf("Robot reached the edge of the grid\n");
    }
}

int main() {
    int direction = RIGHT; // Default direction is right
    int row = start[0]; // Default starting row is 0
    int col = start[1]; // Default starting column is 0

    // Move the robot in the specified direction until it reaches the edge of the grid
    while (row < ROWS && col < COLS) {
        moveRobot(direction, row, col);

        // Check if the robot has reached the edge of the grid
        if (row < ROWS && col < COLS) {
            printf("Robot moved %d steps in the %d direction\n", row, direction);
            direction = (direction + 1) % 4; // Change direction after each step
        } else {
            printf("Robot reached the edge of the grid\n");
            break;
        }
    }

    return 0;
}