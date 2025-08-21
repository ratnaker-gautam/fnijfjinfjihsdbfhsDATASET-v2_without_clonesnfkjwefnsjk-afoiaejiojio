//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10  // Size of the maze

// Function prototypes
void printMaze(int maze[N][N]);
bool isSafe(int maze[N][N], int x, int y);
bool findPath(int maze[N][N], int x, int y, int sol[N][N]);
void initializeMaze(int maze[N][N]);

// Main function
int main() {
    // Define the maze
    int maze[N][N];
    int solution[N][N] = {0};

    // Initialize maze
    initializeMaze(maze);
    
    printf("Maze:\n");
    printMaze(maze);
    
    if (findPath(maze, 0, 0, solution)) {
        printf("\nSolution Path:\n");
        printMaze(solution);
    } else {
        printf("\nNo valid solution found!\n");
    }

    return 0;
}

// Function to print the maze or solution
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf("1 ");  // Path
            else if (maze[i][j] == 0)
                printf("0 ");  // Wall
            else
                printf("* ");  // Solution path
        }
        printf("\n");
    }
}

// Function to check if the cell (x, y) is safe to visit
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive utility function to find path
bool findPath(int maze[N][N], int x, int y, int sol[N][N]) {
    // Check if (x, y) is the goal (bottom-right corner)
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return true;
    }

    // Check if the current position is valid
    if (isSafe(maze, x, y)) {
        // Mark the current cell as part of the solution path
        sol[x][y] = 1;

        // Move forward in the x direction
        if (findPath(maze, x + 1, y, sol))
            return true;

        // If moving in x direction doesn't lead to a solution,
        // then try moving down in the y direction
        if (findPath(maze, x, y + 1, sol))
            return true;

        // If none of the above movements work,
        // then backtrack: unmark this cell
        sol[x][y] = 0;
        return false;
    }
    return false;
}

// Function to initialize the maze with 1s (paths) and 0s (walls)
void initializeMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            // For example purposes, creating a simple maze layout
            if ((i == 0 && j != N-1) || (i == N-1 && j != 0) || 
                (j == 0 && i != N-1) || (j == N-1 && i != 0) ||
                (i == j && j % 2 == 0 && i != N - 1 && i != 0))
                maze[i][j] = 1; // Path
            else
                maze[i][j] = 0; // Wall
        }
    }
}