//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Size of the maze

// Function prototypes
void printMaze(int maze[N][N]);
int solveMaze(int maze[N][N], int x, int y, int sol[N][N]);
int isSafe(int maze[N][N], int x, int y);

// Main function
int main() {
    int maze[N][N] = {
        {1, 0, 0, 0, 0},
        {1, 1, 0, 1, 1},
        {0, 1, 0, 0, 0},
        {0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1}
    };
    
    int solution[N][N] = {0}; // To store the solution path

    printf("Given Maze:\n");
    printMaze(maze);

    if (solveMaze(maze, 0, 0, solution) == 1) {
        printf("\nSolution Path:\n");
        printMaze(solution);
    } else {
        printf("\nNo solution exists!\n");
    }
    
    return 0;
}

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf(" %c ", ' ');
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
}

// Function to check if x, y is safe to go
int isSafe(int maze[N][N], int x, int y) {
    // Check if x and y are within the bounds of the maze and the cell is not blocked
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function to solve the maze using backtracking
int solveMaze(int maze[N][N], int x, int y, int sol[N][N]) {
    // Check if (x, y) is the goal
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1; // Mark (x, y) as part of solution path
        return 1;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y) == 1) {
        // Mark x, y as part of solution path
        sol[x][y] = 1;

        // Move forward in the x direction
        if (solveMaze(maze, x + 1, y, sol) == 1) {
            return 1;
        }
        
        // If moving in x direction doesn't lead to a solution, then move down in y direction
        if (solveMaze(maze, x, y + 1, sol) == 1) {
            return 1;
        }

        // If none of the above movements work, BACKTRACK: unmark x, y as part of solution path
        sol[x][y] = 0;
        return 0;
    }
    
    return 0; // Returns false if x, y is not valid
}