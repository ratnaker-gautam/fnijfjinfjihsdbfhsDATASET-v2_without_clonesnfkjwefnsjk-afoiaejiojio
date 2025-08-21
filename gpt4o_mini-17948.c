//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define ROW 5
#define COL 5

// Maze representation
int maze[ROW][COL] = {
    { 1, 0, 1, 1, 1 },
    { 1, 0, 1, 0, 1 },
    { 1, 1, 1, 0, 1 },
    { 0, 0, 0, 0, 1 },
    { 1, 1, 1, 1, 1 }
};

// Directions to move in the maze (down, up, right, left)
int direction[4][2] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };

// Function prototypes
void printMaze(int maze[ROW][COL], int path[ROW][COL]);
int solveMaze(int maze[ROW][COL], int x, int y, int path[ROW][COL]);

int main() {
    int path[ROW][COL] = {0}; // Create a path array initialized to zero

    // Print the initial maze
    printf("Maze:\n");
    printMaze(maze, path);

    // Start solving the maze from the top-left corner (0, 0)
    if (solveMaze(maze, 0, 0, path)) {
        printf("\nPath found:\n");
        printMaze(maze, path);
    } else {
        printf("\nNo path found.\n");
    }

    return 0;
}

// Function to print the maze
void printMaze(int maze[ROW][COL], int path[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (path[i][j] == 1)
                printf(" * "); // Print path
            else if (maze[i][j] == 1)
                printf("   "); // Print open path
            else
                printf(" # "); // Print wall
        }
        printf("\n");
    }
}

// Function to solve the maze using DFS
int solveMaze(int maze[ROW][COL], int x, int y, int path[ROW][COL]) {
    // If (x, y) is out of bounds or not a valid path, return false
    if (x < 0 || x >= ROW || y < 0 || y >= COL || maze[x][y] == 0 || path[x][y] == 1) {
        return 0;
    }

    // Mark the current cell as part of the path
    path[x][y] = 1;

    // If we have reached the bottom-right corner, return true
    if (x == ROW - 1 && y == COL - 1) {
        return 1;
    }

    // Try moving in all four possible directions
    for (int i = 0; i < 4; i++) {
        int nextX = x + direction[i][0];
        int nextY = y + direction[i][1];

        // Recursively attempt to solve from the new position
        if (solveMaze(maze, nextX, nextY, path)) {
            return 1; // Path found
        }
    }

    // Backtrack: unmark this cell in the path as no valid path was found
    path[x][y] = 0;
    return 0; // No path found from this cell
}