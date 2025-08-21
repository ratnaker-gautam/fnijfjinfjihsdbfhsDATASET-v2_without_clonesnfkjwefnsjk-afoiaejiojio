//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define ROW 6
#define COL 6

// Structure to hold a point's coordinates
typedef struct {
    int x, y;
} Point;

// Define directions for movement
const Point directions[4] = {
    {1, 0},   // down
    {-1, 0},  // up
    {0, 1},   // right
    {0, -1}   // left
};

// Function Prototypes
bool isSafe(int grid[ROW][COL], int x, int y);
void printSolution(int sol[ROW][COL]);
bool solveMazeUtil(int grid[ROW][COL], int x, int y, int sol[ROW][COL]);
bool solveMaze(int grid[ROW][COL]);

// Main function
int main() {
    int maze[ROW][COL] = {
        {1, 0, 0, 0, 0, 0},
        {1, 1, 0, 1, 1, 0},
        {0, 1, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 1},
        {0, 0, 0, 0, 0, 1}
    };

    if (!solveMaze(maze)) {
        printf("Solution doesn't exist\n");
    }
    return 0;
}

// Function to check if (x, y) is valid index for N*N maze
bool isSafe(int grid[ROW][COL], int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && grid[x][y] == 1);
}

// Function to print the solution matrix
void printSolution(int sol[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf(" %d ", sol[i][j]);
        }
        printf("\n");
    }
}

// Recursive utility function to solve the maze problem
bool solveMazeUtil(int grid[ROW][COL], int x, int y, int sol[ROW][COL]) {
    // If (x,y) is the bottom-right corner (destination)
    if (x == ROW - 1 && y == COL - 1) {
        sol[x][y] = 1;
        return true;
    }

    // Check if current position is valid
    if (isSafe(grid, x, y)) {
        // Mark x, y as part of solution path
        sol[x][y] = 1;

        // Move in each direction and check if solution exists
        for (int i = 0; i < 4; i++) {
            int newX = x + directions[i].x;
            int newY = y + directions[i].y;

            // Check recursively if the next square leads to a solution
            if (solveMazeUtil(grid, newX, newY, sol)) {
                return true;
            }
        }

        // If no direction worked out, backtrack
        sol[x][y] = 0;
    }
    return false;
}

// Function to solve the maze
bool solveMaze(int grid[ROW][COL]) {
    int sol[ROW][COL] = { {0} }; // Solution matrix initialized to 0

    if (!solveMazeUtil(grid, 0, 0, sol)) {
        return false; // No solution found
    }

    printSolution(sol); // Print the solution
    return true;
}