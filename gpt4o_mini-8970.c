//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 7

// A utility function to print the maze
void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// A function to check if x, y is valid index for N*N maze
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// A recursive function to solve the Maze problem using Backtracking
bool solveMazeUtil(int maze[N][N], int x, int y, char path[], int step) {
    // If (x, y) is the bottom-right corner of the maze
    if (x == N - 1 && y == N - 1) {
        path[step] = '\0'; // terminate the path
        printf("Path found: %s\n", path);
        return true;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        maze[x][y] = 0; // Mark it visited
        path[step] = '(' + y + 1; // Store the column (1-based index)
        path[step + 1] = ','; // Store a comma
        path[step + 2] = ')'; // Store the closing parentheses
        step += 3; // Increment path length

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, path, step)) {
            return true;
        }

        // If moving in x direction doesn't work then move down in y direction
        if (solveMazeUtil(maze, x, y + 1, path, step)) {
            return true;
        }

        // Backtrack: unmark x, y as part of solution path
        maze[x][y] = 1; // Unmark it
        step -= 3; // Reduce path length
    }
    return false;
}

// The function to solve the maze problem
void solveMaze(int maze[N][N]) {
    char path[100]; // Store the path
    if (solveMazeUtil(maze, 0, 0, path, 0) == false) {
        printf("No Path found\n");
    } else {
        printf("Maze Solution:\n");
        printMaze((char(*)[N])maze);
    }
}

// Driver program to test above functions
int main() {
    // Maze initialization
    int maze[N][N] = {
        { 1, 0, 0, 0, 0, 0, 0 },
        { 1, 1, 1, 0, 1, 1, 0 },
        { 0, 0, 1, 0, 0, 0, 0 },
        { 0, 1, 1, 1, 1, 1, 1 },
        { 0, 0, 0, 0, 0, 0, 1 },
        { 0, 1, 0, 0, 1, 0, 1 },
        { 0, 1, 1, 1, 1, 1, 1 }
    };

    printf("Initial Maze:\n");
    printMaze((char(*)[N])maze);
    
    // Solving the maze
    solveMaze(maze);
    return 0;
}