//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5 // Size of the maze

// Function prototypes
void printMaze(int maze[N][N]);
bool findPath(int maze[N][N], int x, int y, int solution[N][N]);
bool isSafe(int maze[N][N], int x, int y);

// Utility function to print the solution
void printSolution(int solution[N][N]) {
    printf("Solution Path:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", solution[i][j]);
        }
        printf("\n");
    }
}

// Print the maze structure
void printMaze(int maze[N][N]) {
    printf("Maze:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", maze[i][j]);
        }
        printf("\n");
    }
}

// Check if cell (x, y) can be included in the solution
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Solve the maze using backtracking
bool findPath(int maze[N][N], int x, int y, int solution[N][N]) {
    // If (x, y) is the destination
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return true;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        solution[x][y] = 1;

        // Move forward in x direction
        if (findPath(maze, x + 1, y, solution))
            return true;

        // If moving in x direction doesn't give solution then
        // Move down in y direction
        if (findPath(maze, x, y + 1, solution))
            return true;

        // If none of the above movements work then
        // Backtrack: Unmark x, y as part of solution path
        solution[x][y] = 0;
        return false;
    }

    return false;
}

// Driver program
int main() {
    // Define a maze
    int maze[N][N] = {
        {1, 0, 0, 0, 0},
        {1, 1, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1}
    };

    int solution[N][N] = {0}; // Create a solution matrix to keep track of the path

    // Print the original maze
    printMaze(maze);

    if (findPath(maze, 0, 0, solution)) {
        printSolution(solution);
    } else {
        printf("No Path Found!\n");
    }

    return 0;
}