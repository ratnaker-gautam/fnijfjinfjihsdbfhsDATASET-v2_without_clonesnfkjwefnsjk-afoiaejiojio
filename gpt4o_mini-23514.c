//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

// Constants for maze dimensions
#define ROWS 5
#define COLS 5

// Function prototypes
void printMaze(int maze[ROWS][COLS]);
int findPath(int maze[ROWS][COLS], int x, int y);
int isSafe(int maze[ROWS][COLS], int x, int y);

// Maze definition (0 represents path, 1 represents wall)
int maze[ROWS][COLS] = {
    {0, 1, 0, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 0, 1, 0},
    {0, 1, 0, 0, 0},
    {0, 0, 1, 1, 0}
};

int main() {
    printf("Original Maze:\n");
    printMaze(maze);

    if (findPath(maze, 0, 0)) {
        printf("Path found:\n");
        printMaze(maze);
    } else {
        printf("No path found!\n");
    }

    return 0;
}

// Function to print the maze
void printMaze(int maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("# "); // Wall
            } else {
                printf(". "); // Path
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Recursive function to find a path through the maze
int findPath(int maze[ROWS][COLS], int x, int y) {
    // If the destination is reached
    if (x == ROWS - 1 && y == COLS - 1) {
        return 1; // path found
    }

    // Check if the current position is safe
    if (isSafe(maze, x, y)) {
        // Mark the cell as part of the path
        maze[x][y] = 2;

        // Move in each possible direction
        if (findPath(maze, x + 1, y)) {
            return 1; // Move down
        }
        if (findPath(maze, x, y + 1)) {
            return 1; // Move right
        }
        if (findPath(maze, x - 1, y)) {
            return 1; // Move up
        }
        if (findPath(maze, x, y - 1)) {
            return 1; // Move left
        }

        // Backtrack
        maze[x][y] = 0;
    }
    return 0; // No path found
}

// Function to check if the position is safe to visit
int isSafe(int maze[ROWS][COLS], int x, int y) {
    // Check if x and y are within the bounds of the maze
    return (x >= 0 && x < ROWS && y >= 0 && y < COLS && maze[x][y] == 0);
}