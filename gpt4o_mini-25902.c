//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10

// Function to display the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf(" # ");
            else if (maze[i][j] == 2)
                printf(" P ");
            else if (maze[i][j] == 3)
                printf(" E ");
            else
                printf("   ");
        }
        printf("\n");
    }
}

// Function to check if a cell is valid for movement
bool isValid(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// DFS function to find the path
bool findPath(int maze[N][N], int x, int y) {
    // If we reached the end
    if (x == N - 1 && y == N - 1) {
        maze[x][y] = 3; // Mark end point
        return true;
    }

    // Check if the current cell is valid
    if (isValid(maze, x, y)) {
        // Mark the cell as part of the path
        maze[x][y] = 2;

        // Move in all possible directions
        if (findPath(maze, x + 1, y)) return true; // down
        if (findPath(maze, x - 1, y)) return true; // up
        if (findPath(maze, x, y + 1)) return true; // right
        if (findPath(maze, x, y - 1)) return true; // left

        // Backtrack if no path is found
        maze[x][y] = 0;
    }
    return false;
}

// Function to create a random maze
void generateMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            maze[i][j] = (rand() % 2); // Randomly choose between 0 (path) and 1 (wall)
        }
    }
    maze[0][0] = 0; // Start point
    maze[N - 1][N - 1] = 0; // End point
}

// Main function
int main() {
    int maze[N][N];
    srand(time(NULL));

    generateMaze(maze);
    printf("Generated Maze:\n");
    printMaze(maze);

    if (findPath(maze, 0, 0)) {
        printf("\nPath found:\n");
        printMaze(maze);
    } else {
        printf("\nNo path available.\n");
    }

    return 0;
}