//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: irregular
#include <stdio.h>
#include <stdbool.h>

#define N 5     // Size of the Maze

// Function prototypes
void printMaze(int maze[N][N]);
bool solveMaze(int maze[N][N], int x, int y, int sol[N][N]);
bool isSafe(int maze[N][N], int x, int y);
void initializeMaze(int maze[N][N]);

// The maze itself
int maze[N][N] = {
    { 0, 1, 0, 0, 0 },
    { 0, 1, 0, 1, 0 },
    { 0, 0, 0, 1, 0 },
    { 0, 1, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};

int main() {
    int sol[N][N] = { { 0, 0, 0, 0, 0 }, 
                      { 0, 0, 0, 0, 0 }, 
                      { 0, 0, 0, 0, 0 }, 
                      { 0, 0, 0, 0, 0 }, 
                      { 0, 0, 0, 0, 0 } };

    if (solveMaze(maze, 0, 0, sol) == false) {
        printf("No solution exists.\n");
    } else {
        printf("Solution path is:\n");
        printMaze(sol);
    }
    return 0;
}

// Function to print the solution matrix
void printMaze(int sol[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (sol[i][j] == 1) {
                printf(" * ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

// Function to check if x, y is a valid move or not
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Recursive function to solve the maze 
bool solveMaze(int maze[N][N], int x, int y, int sol[N][N]) {
    // If (x, y) is the bottom-right corner, we are done
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return true;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y) == true) {
        // Mark x, y as part of solution path
        sol[x][y] = 1;

        // Move forward in x direction
        if (solveMaze(maze, x + 1, y, sol) == true) {
            return true;
        }

        // If moving in x direction doesn't give a solution, 
        // then move down in y direction
        if (solveMaze(maze, x, y + 1, sol) == true) {
            return true;
        }

        // If none of the above movements work then 
        // BACKTRACK: unmark x, y as part of solution path
        sol[x][y] = 0;
        return false;
    }
    return false;
}