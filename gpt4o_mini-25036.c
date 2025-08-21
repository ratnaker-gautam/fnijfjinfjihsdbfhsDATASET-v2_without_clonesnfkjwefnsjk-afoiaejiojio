//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the size of the maze
#define ROW 5
#define COL 5

// Maze structure
int maze[ROW][COL] = {
    {1, 0, 0, 0, 0},
    {1, 1, 1, 1, 0},
    {0, 0, 0, 1, 0},
    {0, 1, 1, 1, 1},
    {0, 0, 0, 0, 1}
};

// Directions: right, down, left, up
int dir[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };

// Function prototypes
bool isSafe(int x, int y);
bool solveMazeUtil(int x, int y, int sol[ROW][COL]);
void printSolution(int sol[ROW][COL]);

// Check if the current position is safe to visit
bool isSafe(int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && maze[x][y] == 1);
}

// Function to solve the maze using DFS
bool solveMazeUtil(int x, int y, int sol[ROW][COL]) {
    // If (x, y) is the bottom right corner, return true
    if (x == ROW - 1 && y == COL - 1) {
        sol[x][y] = 1;
        return true;
    }

    // Check if current position is safe
    if (isSafe(x, y)) {
        // Mark x, y as part of solution path
        sol[x][y] = 1;

        // Move in each direction
        for (int i = 0; i < 4; i++) {
            int newX = x + dir[i][0];
            int newY = y + dir[i][1];
            if (solveMazeUtil(newX, newY, sol)) {
                return true;
            }
        }

        // If none of the moves work out, backtrack
        sol[x][y] = 0;
    }

    return false;
}

// Function to print the solution
void printSolution(int sol[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf(" %d ", sol[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    int sol[ROW][COL] = { {0, 0, 0, 0, 0},
                          {0, 0, 0, 0, 0},
                          {0, 0, 0, 0, 0},
                          {0, 0, 0, 0, 0},
                          {0, 0, 0, 0, 0} };

    if (solveMazeUtil(0, 0, sol)) {
        printSolution(sol);
    } else {
        printf("No solution exists\n");
    }

    return 0;
}