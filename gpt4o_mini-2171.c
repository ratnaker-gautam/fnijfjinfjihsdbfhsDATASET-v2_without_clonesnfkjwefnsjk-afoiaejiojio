//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10  // Size of the maze

// Directions for moving in the maze (UP, DOWN, LEFT, RIGHT)
int rowDir[] = {-1, 1, 0, 0};
int colDir[] = {0, 0, -1, 1};

// Function to display the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%2d ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if (x, y) is a valid cell in the maze
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Recursive utility function to solve the maze using backtracking
bool solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    // Base case: If (x, y) is the bottom-right corner of the maze
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1; // Mark the path
        return true;
    }

    // Check if the current position is safe
    if (isSafe(maze, x, y)) {
        // Mark the current cell as part of the solution path
        solution[x][y] = 1;

        // Move in all four possible directions
        for (int dir = 0; dir < 4; dir++) {
            int newX = x + rowDir[dir];
            int newY = y + colDir[dir];

            if (solveMazeUtil(maze, newX, newY, solution)) {
                return true;
            }
        }

        // If no move worked, backtrack and unmark x, y as part of solution path
        solution[x][y] = 0;
    }

    return false;
}

// Primary function to solve the maze
bool solveMaze(int maze[N][N]) {
    // Solution matrix
    int solution[N][N];

    // Initialize the solution matrix with zeros
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            solution[i][j] = 0;
        }
    }

    // Start from the top-left corner
    if (solveMazeUtil(maze, 0, 0, solution) == false) {
        printf("No solution exists\n");
        return false;
    }

    printMaze(solution);
    return true;
}

// Main function where the execution starts
int main() {
    // Example maze (0 - path, 1 - wall)
    int maze[N][N] = {
        {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 1, 1, 1, 0, 1, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 1, 1, 0},
        {0, 1, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 1, 1, 1, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {1, 1, 1, 1, 1, 1, 0, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0}
    };

    printf("Initial Maze:\n");
    printMaze(maze);
    printf("\nSolving the Maze:\n");
    
    solveMaze(maze);

    return 0;
}