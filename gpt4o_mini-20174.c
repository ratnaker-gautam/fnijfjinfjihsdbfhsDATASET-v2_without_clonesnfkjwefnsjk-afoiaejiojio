//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Define the size of the maze
#define TRUE 1
#define FALSE 0

// Function prototypes
void printMaze(int maze[N][N]);
int findPath(int maze[N][N], int x, int y, int path[N][N]);
int isSafe(int maze[N][N], int x, int y);
void initializeMaze(int maze[N][N]);

// Main function
int main() {
    int maze[N][N];
    int path[N][N] = {0}; // Path to be found
    initializeMaze(maze);

    printf("Here's the maze we are going to explore:\n");
    printMaze(maze);

    printf("Let's see if we can find a path through this maze!\n");
    if (findPath(maze, 0, 0, path)) {
        printf("We found a path through the maze! Here's how it looks:\n");
        printMaze(path);
    } else {
        printf("Oh no! There seems to be no path through this maze!\n");
    }

    return 0;
}

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf("  ");
            else if (maze[i][j] == 2)
                printf(". "); // Path
            else
                printf("X "); // Wall
        }
        printf("\n");
    }
    printf("\n");
}

// Function to find path using DFS
int findPath(int maze[N][N], int x, int y, int path[N][N]) {
    // Check if the current position is the goal
    if (x == N - 1 && y == N - 1) {
        path[x][y] = 2; // Mark the path
        return TRUE;
    }

    // Check if it's safe to move to position (x, y)
    if (isSafe(maze, x, y)) {
        // Mark the position as part of the path
        path[x][y] = 2;

        // Explore moving in all four directions
        if (findPath(maze, x + 1, y, path)) // Down
            return TRUE;
        if (findPath(maze, x, y + 1, path)) // Right
            return TRUE;
        if (findPath(maze, x - 1, y, path)) // Up
            return TRUE;
        if (findPath(maze, x, y - 1, path)) // Left
            return TRUE;

        // Backtrack if no direction worked
        path[x][y] = 0;
    }
    return FALSE;
}

// Function to check if the current position is safe
int isSafe(int maze[N][N], int x, int y) {
    // Check boundaries and if the cell is not a wall
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Function to initialize maze with walls
void initializeMaze(int maze[N][N]) {
    int temp[N][N] = {
        {1, 1, 1, 1, 1},
        {0, 0, 1, 0, 1},
        {1, 0, 1, 0, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1}
    };

    // Copy temporary maze into maze
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            maze[i][j] = temp[i][j];
        }
    }
}