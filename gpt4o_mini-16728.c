//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10 // Size of the maze (10x10)

// Function prototypes
void printMaze(char maze[N][N]);
bool isSafe(int maze[N][N], int x, int y);
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]);
void printSolution(int sol[N][N]);

// Shape-shifting maze
char maze[N][N] = {
    { '1', '0', '1', '1', '1', '1', '1', '0', '1', '2' },
    { '1', '0', '1', '0', '0', '0', '1', '0', '0', '1' },
    { '1', '0', '1', '0', '1', '1', '1', '1', '0', '1' },
    { '1', '0', '1', '0', '1', '0', '0', '0', '0', '1' },
    { '1', '1', '1', '0', '1', '1', '1', '1', '1', '1' },
    { '0', '0', '0', '0', '0', '0', '0', '1', '0', '1' },
    { '1', '1', '1', '1', '1', '1', '1', '1', '0', '1' },
    { '1', '0', '0', '0', '0', '0', '0', '0', '0', '1' },
    { '1', '1', '1', '1', '1', '1', '1', '1', '1', '1' },
    { '0', '0', '0', '0', '0', '0', '0', '1', '0', '1' }
};

// Maze solver function
bool solveMaze() {
    int sol[N][N] = { {0} }; // Solution path
    if (solveMazeUtil(maze, 0, 0, sol) == false) {
        printf("Solution doesn't exist\n");
        return false;
    }
    printSolution(sol);
    return true;
}

// Recursive utility to solve the maze
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // If (x,y is goal) return true
    if (x == N-1 && y == N-1) {
        sol[x][y] = 1;
        return true;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y) == true) {
        // Mark x, y as part of solution path
        sol[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, sol) == true)
            return true;

        // If moving in x direction doesn't give solution then
        // Move down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol) == true)
            return true;

        // If none of the above movements work then BACKTRACK:
        sol[x][y] = 0;
        return false;
    }
    return false;
}

// Check if x, y is valid index for N*N maze
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == '0');
}

// Print the maze solution
void printSolution(int sol[N][N]) {
    printf("Following is the path through the maze:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (sol[i][j] == 1)
                printf(" * ");
            else
                printf(" . ");
        }
        printf("\n");
    }
}

// Print the original maze
void printMaze(char maze[N][N]) {
    printf("Maze layout:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %c ", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    printf("Welcome to the Shape-Shifting Maze Route Finder!\n\n");
    printMaze(maze);
    if (solveMaze() == false)
        printf("No path found!\n");
    return 0;
}