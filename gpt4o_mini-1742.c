//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5 // Size of the maze (N x N)

#define WALL 1
#define PATH 0

// Function declarations
void printMaze(int maze[N][N]);
bool isSafe(int maze[N][N], int x, int y);
bool findPath(int maze[N][N], int x, int y, int sol[N][N]);
void initializeSolution(int sol[N][N]);

int main() {
    // Maze where 1 represents a wall and 0 represents a path
    int maze[N][N] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 0, 1, 1, 0}
    };

    int solution[N][N];
    initializeSolution(solution);
    
    if (findPath(maze, 0, 0, solution)) {
        printf("A path exists through the maze:\n");
        printMaze(solution);
    } else {
        printf("No path exists through the maze.\n");
    }
    
    return 0;
}

// Initializes the solution matrix
void initializeSolution(int sol[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            sol[i][j] = 0; // Initialize all cells as 0 (not visited)
        }
    }
}

// Prints the maze or solution matrix
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == WALL) {
                printf("1 "); // Print walls
            } else if (maze[i][j] == PATH) {
                printf("0 "); // Print paths
            } else {
                printf("* "); // Print path taken in solution
            }
        }
        printf("\n");
    }
}

// Checks if the current position is safe
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == PATH);
}

// Recursively finds the path using backtracking
bool findPath(int maze[N][N], int x, int y, int sol[N][N]) {
    // If (x, y) is the destination (bottom-right corner)
    if (x == N-1 && y == N-1) {
        sol[x][y] = 1; // Mark the destination in the solution
        return true;
    }

    // Check if the current cell is valid
    if (isSafe(maze, x, y)) {
        sol[x][y] = 1; // Mark the cell in the solution
        
        // Move in all four possible directions
        if (findPath(maze, x + 1, y, sol)) { // Down
            return true;
        }
        if (findPath(maze, x, y + 1, sol)) { // Right
            return true;
        }
        if (findPath(maze, x - 1, y, sol)) { // Up
            return true;
        }
        if (findPath(maze, x, y - 1, sol)) { // Left
            return true;
        }

        // If none of the above movements work, then backtrack
        sol[x][y] = 0; // Unmark the cell
        return false;
    }

    return false;
}