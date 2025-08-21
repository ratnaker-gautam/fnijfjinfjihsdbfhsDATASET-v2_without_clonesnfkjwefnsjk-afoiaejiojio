//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define N 5

// Function prototypes
void printMaze(int maze[N][N]);
int isSafe(int maze[N][N], int x, int y);
int solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]);
void printSolution(int solution[N][N]);

// Main function
int main() {
    int maze[N][N] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {1, 1, 0, 0, 0},
        {0, 1, 1, 1, 0}
    };
    
    int solution[N][N] = { {0} };
    
    printf("Original Maze:\n");
    printMaze(maze);
    
    if (solveMazeUtil(maze, 0, 0, solution) == 1) {
        printf("\nSolution Path:\n");
        printSolution(solution);
    } else {
        printf("\nNo solution exists\n");
    }
    
    return 0;
}

// Function to print the maze
void printMaze(int maze[N][N]) {
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if x, y is valid index for N*N maze
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// A recursive utility function to solve Maze problem
int solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return 1;
    }
    
    if (isSafe(maze, x, y) == 1) {
        solution[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, solution) == 1) {
            return 1;
        }
        
        // If moving in x direction doesn't lead to a solution then
        // move down in y direction
        if (solveMazeUtil(maze, x, y + 1, solution) == 1) {
            return 1;
        }
        
        // If none of the above movements work then unmark x,y
        solution[x][y] = 0;
        return 0;
    }
    
    return 0;
}

// Function to print the solution path
void printSolution(int solution[N][N]) {
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            printf(" %d ", solution[i][j]);
        }
        printf("\n");
    }
}