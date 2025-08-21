//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

// Define the size of the maze
#define N 6

// Create a maze
int maze[N][N] = {
    { 1, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 1, 1, 0 },
    { 0, 1, 0, 0, 1, 0 },
    { 0, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 1, 1, 1, 1 }
};

// Function to check if the position is valid for moving
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function to solve the maze using backtracking
int solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // If (x,y) is the bottom-right corner, we've reached the end
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1; // Mark the solution path
        return 1;
    }

    // Check if current move is valid
    if (isSafe(maze, x, y)) {
        sol[x][y] = 1; // Mark the cell as part of the solution path

        // Move Forward in x direction
        if (solveMazeUtil(maze, x + 1, y, sol) == 1) {
            return 1;
        }

        // If moving in x direction does not lead to a solution
        // then move down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol) == 1) {
            return 1;
        }

        // If none of the above movements work then BACKTRACK:
        sol[x][y] = 0; // Unmark the cell
        return 0;
    }
    return 0;
}

// Function to solve the maze
int solveMaze(int maze[N][N]) {
    int sol[N][N] = { { 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0 } };

    if (solveMazeUtil(maze, 0, 0, sol) == 0) {
        printf("Solution doesn't exist");
        return 0;
    }

    printSolution(sol);
    return 1;
}

// Function to print the solution path
void printSolution(int sol[N][N]) {
    printf("The path through the maze is:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", sol[i][j]);
        }
        printf("\n");
    }
}

int main() {
    printf("Welcome to the Maze Route Finder!\n");
    printf("Finding a path from the top-left to bottom-right corner...\n");
    
    if (solveMaze(maze) == 0) {
        printf("No path found! The maze is unsolvable.\n");
    } else {
        printf("Path found successfully!\n");
    }

    return 0;
}