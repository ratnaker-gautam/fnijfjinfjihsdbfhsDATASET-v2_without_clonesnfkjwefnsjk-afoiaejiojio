//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Size of the maze

// Function prototypes
void printMaze(int maze[N][N]);
int isSafe(int maze[N][N], int x, int y);
int solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]);
void printSolution(int solution[N][N]);

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf("  #  "); // Wall
            else
                printf("  .  "); // Path
        }
        printf("\n");
    }
}

// Function to check if the position is safe to move
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Recursive function to solve the maze
int solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    // If (x,y) is the bottom right corner, return true
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return 1;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of the solution path
        solution[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, solution))
            return 1;

        // If moving in x direction doesn't give a solution then
        // move down in y direction
        if (solveMazeUtil(maze, x, y + 1, solution))
            return 1;

        // If none of the above movements work then BACKTRACK:
        solution[x][y] = 0;
        return 0;
    }

    return 0;
}

// Function to solve the maze problem
void solveMaze(int maze[N][N]) {
    int solution[N][N] = { {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0} };

    if (solveMazeUtil(maze, 0, 0, solution) == 0) {
        printf("Solution doesn't exist\n");
        return;
    }

    printSolution(solution);
}

// Function to print the solution
void printSolution(int solution[N][N]) {
    printf("Solution path:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (solution[i][j] == 1)
                printf("  *  "); // Path taken
            else
                printf("  .  "); // No path
        }
        printf("\n");
    }
}

int main() {
    int maze[N][N] = { { 0, 1, 0, 0, 0 },
                       { 0, 1, 0, 1, 0 },
                       { 0, 0, 0, 1, 0 },
                       { 1, 1, 0, 0, 0 },
                       { 0, 0, 0, 1, 0 } };

    printf("Maze to be solved:\n");
    printMaze(maze);

    solveMaze(maze);

    return 0;
}