//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5  // Size of the maze

// A structure to represent a position in the maze
typedef struct {
    int x, y;
} Position;

// A maze represented as a 2D array
int maze[N][N] = {
    { 1, 0, 1, 1, 1 },
    { 1, 0, 1, 0, 0 },
    { 1, 1, 1, 0, 1 },
    { 0, 0, 0, 1, 1 },
    { 1, 1, 0, 0, 1 }
};

// Arrays to represent the movement in the maze
int row[] = { -1, 0, 1, 0 };
int col[] = { 0, -1, 0, 1 };

// Function prototypes
bool isSafe(int maze[N][N], int x, int y);
bool solveMazeUtil(int maze[N][N], int x, int y, Position path[], int *stepCount);
void printSolution(Position path[], int stepCount);

int main() {
    Position path[N * N];  // Array to store the path taken
    int stepCount = 0;      // Counter for steps taken

    // Sherlock's first case - The intriguing maze
    printf("Sherlock Holmes is on the case to navigate the treacherous maze...\n");

    if (solveMazeUtil(maze, 0, 0, path, &stepCount) == false) {
        printf("Alas, no solution exists for the maze!\n");
    } else {
        printSolution(path, stepCount);
    }

    return 0;
}

// Check if (x, y) is a valid position in the maze
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Utility function to solve the maze using recursion and backtracking
bool solveMazeUtil(int maze[N][N], int x, int y, Position path[], int *stepCount) {
    // If (x, y) is the goal, add to path and return true
    if (x == N - 1 && y == N - 1) {
        path[*stepCount].x = x;
        path[*stepCount].y = y;
        (*stepCount)++;
        return true;
    }

    // Check if the current position is safe
    if (isSafe(maze, x, y)) {
        path[*stepCount].x = x;
        path[*stepCount].y = y;
        (*stepCount)++;

        // Explore the four possible directions
        for (int i = 0; i < 4; i++) {
            if (solveMazeUtil(maze, x + row[i], y + col[i], path, stepCount))
                return true;
        }

        // If none of the directions work out, backtrack
        (*stepCount)--; // Remove current position from path
        return false;
    }
    
    return false; // If position is not safe
}

// Function to print the solution path
void printSolution(Position path[], int stepCount) {
    printf("Sherlock successfully navigated the following path through the maze:\n");
    for (int i = 0; i < stepCount; i++) {
        printf("Step %d: (%d, %d)\n", i + 1, path[i].x + 1, path[i].y + 1);  // +1 for human readable format
    }
}