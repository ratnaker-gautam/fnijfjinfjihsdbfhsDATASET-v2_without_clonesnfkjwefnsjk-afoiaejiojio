//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define N 5  // Size of the maze

// Function prototypes
void printMaze(char maze[N][N]);
int solveMaze(char maze[N][N], int x, int y, int path[N][N]);
int isSafe(char maze[N][N], int x, int y);

int main() {
    char maze[N][N] = {
        {'0', '1', '0', '0', '0'},
        {'0', '1', '0', '1', '0'},
        {'0', '0', '0', '1', '0'},
        {'0', '1', '0', '0', '0'},
        {'0', '0', '0', '1', '0'}
    };

    // Path array to hold the solution
    int path[N][N] = { {0} };

    printf("Maze:\n");
    printMaze(maze);

    if (solveMaze(maze, 0, 0, path)) {
        printf("Solution found:\n");
        printMaze((char*)path); // Print path as binary matrix
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}

// Function to print the maze
void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Recursive function to solve the maze
int solveMaze(char maze[N][N], int x, int y, int path[N][N]) {
    // If (x,y) is the bottom-right corner, mark it as part of the path
    if (x == N-1 && y == N-1) {
        path[x][y] = 1;
        return 1;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        path[x][y] = 1;

        // Move forward in x direction
        if (solveMaze(maze, x + 1, y, path))
            return 1;

        // If moving in x direction doesn't give solution then 
        // move down in y direction
        if (solveMaze(maze, x, y + 1, path))
            return 1;

        // If none of the above movements work then BACKTRACK: 
        // unmark x, y as part of solution path
        path[x][y] = 0;
        return 0;
    }

    return 0;
}

// Function to check if x, y is valid index for N*N maze
int isSafe(char maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == '0');
}