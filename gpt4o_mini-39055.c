//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define N 5  // Size of the maze

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf(" ▓ ");  // Path
            } else if (maze[i][j] == 0) {
                printf("   ");  // Wall
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if x, y is valid index for N*N maze
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function to find the path
int findPath(int maze[N][N], int x, int y, int solution[N][N]) {
    // If (x, y) is the bottom-right corner of the maze
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return 1;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        solution[x][y] = 1;

        // Move forward in x direction
        if (findPath(maze, x + 1, y, solution))
            return 1;

        // If moving in x direction doesn't give solution then
        // Move down in y direction
        if (findPath(maze, x, y + 1, solution))
            return 1;

        // If none of the above movements work then
        // BACKTRACK: unmark x, y as part of solution path
        solution[x][y] = 0;
        return 0;
    }
    return 0;
}

// Function to solve the Maze problem
void solveMaze(int maze[N][N]) {
    int solution[N][N] = {0};

    if (findPath(maze, 0, 0, solution) == 0) {
        printf("There is no path in the maze!\n");
    } else {
        printMaze(solution);
    }
}

int main() {
    // Example maze (1 is the path and 0 is the wall)
    int maze[N][N] = {
        {1, 0, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 0, 1},
        {0, 0, 1, 0, 1},
        {1, 1, 1, 1, 1}
    };

    printf("Maze Representation:\n");
    printMaze(maze);

    printf("Finding path through the maze...\n");
    solveMaze(maze);

    return 0;
}