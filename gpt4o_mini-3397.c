//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10 // Define the dimensions of the maze

// Directions for movement: right, down, left, up
int rowDir[] = {0, 1, 0, -1};
int colDir[] = {1, 0, -1, 0};

// Function to print the maze
void printMaze(char maze[N][N], int path[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            if (path[r][c] == 1) {
                printf(" P "); // Indicate path
            } else {
                printf(" %c ", maze[r][c]);
            }
        }
        printf("\n");
    }
}

// Function to check if a cell is valid for moving into
bool isSafe(int maze[N][N], int row, int col, int path[N][N]) {
    return (row >= 0 && col >= 0 && row < N && col < N &&
            maze[row][col] == 1 && path[row][col] == 0);
}

// Recursive function to find the maze route
bool mazeRoute(int maze[N][N], int path[N][N], int row, int col) {
    // Destination cell
    if (row == N - 1 && col == N - 1) {
        path[row][col] = 1; // Mark the destination
        return true;
    }

    if (isSafe(maze, row, col, path)) {
        path[row][col] = 1; // Mark the cell as part of the path

        // Attempt to move in all four directions
        for (int dir = 0; dir < 4; dir++) {
            int newRow = row + rowDir[dir];
            int newCol = col + colDir[dir];
            if (mazeRoute(maze, path, newRow, newCol)) {
                return true; // Return true if route found
            }
        }

        path[row][col] = 0; // Unmark the cell, backtrack
    }
    return false; // Return false if no route found
}

// Main function
int main() {
    int maze[N][N] = {
        {1, 0, 0, 1, 0, 0, 0, 1, 0, 0},
        {1, 1, 0, 1, 1, 1, 0, 1, 1, 1},
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 1},
        {0, 1, 1, 1, 1, 0, 1, 1, 0, 1},
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 1},
        {0, 0, 1, 1, 1, 1, 1, 0, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 0, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    };

    int path[N][N] = {0}; // Initialize path array to 0

    // Print the original maze
    printf("Maze:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", maze[i][j]);
        }
        printf("\n");
    }

    // Finding the route
    if (mazeRoute(maze, path, 0, 0)) {
        printf("\nPath through the maze:\n");
        printMaze(maze, path); // Call function to print the path
    } else {
        printf("No path found!\n");
    }

    return 0;
}