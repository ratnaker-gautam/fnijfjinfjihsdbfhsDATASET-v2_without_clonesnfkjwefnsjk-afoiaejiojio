//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: recursive
#include <stdio.h>
#include <stdbool.h>

#define GRID_SIZE 5

// Directions for movement: up, down, left, right
int move[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

// Function to check if the new position is within the grid and free
bool isSafe(int x, int y, bool visited[GRID_SIZE][GRID_SIZE]) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && !visited[x][y]);
}

// Recursive function to control the robot's movement
void moveRobot(int x, int y, int destX, int destY, bool visited[GRID_SIZE][GRID_SIZE], int *steps) {
    // Mark the current position as visited
    visited[x][y] = true;
    
    // Base case: if the robot has reached the destination
    if (x == destX && y == destY) {
        printf("Reached Destination at (%d, %d) in %d steps!\n", x, y, *steps);
        return;
    }

    // Explore all possible moves
    for (int i = 0; i < 4; i++) {
        int newX = x + move[i][0];
        int newY = y + move[i][1];

        // If the move is safe, continue to the new position
        if (isSafe(newX, newY, visited)) {
            (*steps)++; // Increment step count
            printf("Moving to (%d, %d) - Step %d\n", newX, newY, *steps);
            moveRobot(newX, newY, destX, destY, visited, steps);
            (*steps)--; // Decrement step count after backtracking
        }
    }

    // Backtrack: unmark the current position
    visited[x][y] = false;
}

int main() {
    bool visited[GRID_SIZE][GRID_SIZE] = {false};
    int steps = 0;

    // Starting point at (0, 0) and destination at (4, 4)
    int startX = 0;
    int startY = 0;
    int destX = 4;
    int destY = 4;

    printf("Starting Robot Movement from (%d, %d) to (%d, %d)\n", startX, startY, destX, destY);
    moveRobot(startX, startY, destX, destY, visited, &steps);

    return 0;
}