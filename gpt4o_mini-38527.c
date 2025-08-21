//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define N 10  // Define the size of the maze

// Function prototypes
void printMaze(int maze[N][N]);
int isSafe(int maze[N][N], int x, int y);
int solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]);
void printSolution(int sol[N][N]);

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf(" 0 ");  // 0 for path
            else
                printf(" 1 ");  // 1 for wall
        }
        printf("\n");
    }
}

// Check if x, y is a valid index for N*N maze
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function to solve the maze
int solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // If (x,y) is the bottom right corner, mark it as part of solution
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return 1;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y) == 1) {
        // Mark x, y as part of solution path
        sol[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, sol))
            return 1;

        // If moving in x direction doesn't give solution then
        // move down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol))
            return 1;

        // If none of the above movements works then
        // BACKTRACK: unmark x, y as part of solution path
        sol[x][y] = 0;
        return 0;
    }

    return 0;
}

// Function to solve the maze
void solveMaze(int maze[N][N]) {
    int sol[N][N];  // To store the solution path

    // Initialize the solution matrix
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            sol[i][j] = 0;

    if (solveMazeUtil(maze, 0, 0, sol) == 0) {
        printf("Solution doesn't exist\n");
        return;
    }

    printSolution(sol);
}

// Function to print the solution matrix
void printSolution(int sol[N][N]) {
    printf("The solution path is:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", sol[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    int maze[N][N] = {
        { 1, 0, 1, 1, 1, 1, 1, 0, 1, 1 },
        { 1, 0, 1, 0, 0, 0, 1, 0, 1, 1 },
        { 1, 1, 1, 1, 0, 1, 1, 0, 1, 1 },
        { 0, 0, 0, 1, 1, 1, 0, 0, 0, 1 },
        { 1, 1, 1, 1, 0, 1, 1, 1, 1, 1 },
        { 0, 1, 1, 1, 0, 0, 0, 0, 1, 0 },
        { 1, 0, 1, 1, 1, 1, 1, 0, 1, 1 },
        { 1, 0, 0, 0, 0, 1, 0, 0, 0, 1 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 0, 1 },
        { 0, 0, 0, 0, 1, 0, 0, 1, 1, 1 }
    };

    printf("The given maze is:\n");
    printMaze(maze);
    solveMaze(maze);
    return 0;
}