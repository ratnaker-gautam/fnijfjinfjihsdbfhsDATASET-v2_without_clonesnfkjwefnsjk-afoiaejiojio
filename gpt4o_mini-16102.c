//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 9
#define COL 10

// Structure to hold the coordinates of a point
typedef struct {
    int row;
    int col;
} Point;

// Function prototypes
void printPath(int path[ROW][COL]);
bool isSafe(int maze[ROW][COL], int row, int col);
bool findPathUtil(int maze[ROW][COL], int path[ROW][COL], int row, int col);
void findPath(int maze[ROW][COL]);

int main() {
    // Define the maze
    int maze[ROW][COL] = {
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 0, 1, 1, 1, 1, 1},
        {0, 0, 1, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 1, 1, 1, 1, 1, 1},
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 1},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 1}
    };

    findPath(maze);
    return 0;
}

// Function to print the path
void printPath(int path[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", path[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell can be visited
bool isSafe(int maze[ROW][COL], int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && maze[row][col] == 1);
}

// Recursive function to find path in the maze
bool findPathUtil(int maze[ROW][COL], int path[ROW][COL], int row, int col) {
    // If (row, col) is the bottom-right corner
    if (row == ROW - 1 && col == COL - 1) {
        path[row][col] = 1;
        return true;
    }

    // Check if the current cell is valid
    if (isSafe(maze, row, col)) {
        // Mark the cell as part of the path
        path[row][col] = 1;

        // Move in the right direction
        if (findPathUtil(maze, path, row + 1, col)) {
            return true;
        }

        // Move downward
        if (findPathUtil(maze, path, row, col + 1)) {
            return true;
        }

        // Backtrack: unmark the cell if it leads to no solution
        path[row][col] = 0;
    }
    return false;
}

// Function to find the path from source to destination
void findPath(int maze[ROW][COL]) {
    int path[ROW][COL] = {0};

    if (findPathUtil(maze, path, 0, 0)) {
        printf("Path found:\n");
        printPath(path);
    } else {
        printf("No path found\n");
    }
}