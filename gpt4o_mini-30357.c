//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define N 10

// Function to print the maze path
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf(" █ ");
            else if (maze[i][j] == 2)
                printf(" . ");
            else
                printf("   ");
        }
        printf("\n");
    }
}

// Function to check if a given cell is valid (within bounds and not a wall)
int isValid(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Recursive function to find the path in maze
int findPath(int maze[N][N], int x, int y) {
    // Check if goal is reached
    if (x == N - 1 && y == N - 1) {
        maze[x][y] = 2; // Mark the path
        return 1;
    }

    // Check if the cell is valid
    if (isValid(maze, x, y)) {
        // Mark the cell as part of the path
        maze[x][y] = 2;

        // Move in the x direction
        if (findPath(maze, x + 1, y))
            return 1;

        // Move in the y direction
        if (findPath(maze, x, y + 1))
            return 1;

        // Backtrack
        maze[x][y] = 0;
    }
    return 0;
}

int main() {
    // Define the maze (0 = path, 1 = wall)
    int maze[N][N] = {
        {0, 1, 0, 0, 0, 0, 1, 1, 1, 1},
        {0, 1, 0, 1, 1, 0, 0, 0, 0, 1},
        {0, 0, 0, 1, 0, 1, 1, 1, 0, 1},
        {1, 1, 0, 1, 0, 0, 0, 1, 0, 1},
        {0, 0, 0, 0, 1, 1, 0, 1, 0, 1},
        {1, 1, 1, 0, 0, 0, 0, 0, 0, 1},
        {0, 0, 1, 1, 1, 1, 1, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 0, 1},
        {0, 0, 0, 0, 0, 0, 1, 1, 0, 0}
    };

    printf("Original Maze:\n");
    printMaze(maze);

    // Find the path
    if (findPath(maze, 0, 0)) {
        printf("\nPath found:\n");
        printMaze(maze);
    } else {
        printf("\nNo path found!\n");
    }

    return 0;
}