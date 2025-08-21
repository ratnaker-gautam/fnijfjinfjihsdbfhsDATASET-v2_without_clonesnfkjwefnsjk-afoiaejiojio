//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 9
#define COL 10

// Function prototypes
bool isSafe(int maze[ROW][COL], int x, int y);
bool solveMazeUtil(int maze[ROW][COL], int x, int y, int sol[ROW][COL]);
void printSolution(int sol[ROW][COL]);

// Function to check if the x and y coordinates are within the bounds of the maze
bool isSafe(int maze[ROW][COL], int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && maze[x][y] == 1);
}

// Recursive utility function to solve the maze problem
bool solveMazeUtil(int maze[ROW][COL], int x, int y, int sol[ROW][COL]) {
    // Check if we have reached the destination
    if (x == ROW - 1 && y == COL - 1) {
        sol[x][y] = 1;
        return true;
    }

    // Check if the current position is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of the solution path
        sol[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, sol))
            return true;

        // If moving in x direction does not lead to a solution then
        // move down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol))
            return true;

        // If none of the above movements work then BACKTRACK:
        sol[x][y] = 0;
        return false;
    }

    return false;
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

// Function to solve the maze and print the solution
bool solveMaze(int maze[ROW][COL]) {
    int sol[ROW][COL] = { { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                          { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                          { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                          { 0, 0, 0, 1, 1, 1, 0, 0, 0, 0 },
                          { 0, 0, 0, 0, 0, 1, 0, 1, 0, 0 },
                          { 0, 0, 0, 0, 0, 1, 0, 1, 1, 0 },
                          { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                          { 0, 0, 1, 1, 1, 1, 1, 0, 0, 1 },
                          { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 } };

    // Check if the solution exists
    if (solveMazeUtil(maze, 0, 0, sol) == false) {
        printf("Solution doesn't exist");
        return false;
    }

    printSolution(sol);
    return true;
}

// Main function
int main() {
    int maze[ROW][COL] = { { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                           { 1, 1, 0, 1, 1, 1, 0, 1, 0, 0 },
                           { 0, 1, 0, 0, 0, 0, 0, 1, 0, 0 },
                           { 0, 1, 1, 1, 0, 1, 0, 1, 0, 0 },
                           { 0, 0, 0, 0, 0, 1, 0, 1, 0, 0 },
                           { 0, 0, 0, 0, 0, 1, 0, 1, 1, 0 },
                           { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                           { 0, 0, 1, 1, 1, 1, 1, 0, 0, 1 },
                           { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 } };

    solveMaze(maze);
    return 0;
}