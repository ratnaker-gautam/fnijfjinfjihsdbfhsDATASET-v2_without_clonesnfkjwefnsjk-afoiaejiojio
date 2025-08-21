//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define N 8

// Maze representation 
int maze[N][N] = {
    {1, 0, 0, 0, 0, 0, 0, 0},
    {1, 1, 1, 0, 1, 1, 1, 1},
    {0, 0, 1, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 0, 1, 1, 1, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 1},
    {0, 0, 1, 1, 1, 1, 1, 1}
};

// Marking the path
int solution[N][N] = {0};

// Directions for moving in the maze: right, down, left, up
int dX[] = {0, 1, 0, -1};
int dY[] = {1, 0, -1, 0};

// Function to print the solution path
void printSolution(int sol[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", sol[i][j]);
        }
        printf("\n");
    }
}

// Recursive function to solve the maze using backtracking
int solveMazeUtil(int x, int y) {
    // Check if we have reached the bottom-right corner
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return 1;
    }

    // Check if the current position is valid
    if (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1) {
        // Mark the position as part of the solution path
        solution[x][y] = 1;

        // Explore all four directions
        for (int i = 0; i < 4; i++) {
            int nextX = x + dX[i];
            int nextY = y + dY[i];
            if (solveMazeUtil(nextX, nextY)) {
                return 1;
            }
        }

        // Backtrack if no path is found
        solution[x][y] = 0;
    }

    return 0;
}

// Function to solve the maze
int solveMaze() {
    if (solveMazeUtil(0, 0) == 0) {
        printf("No solution exists");
        return 0;
    }

    printSolution(solution);
    return 1;
}

// Main function
int main() {
    printf("Solving the Maze...\n");
    solveMaze();
    return 0;
}