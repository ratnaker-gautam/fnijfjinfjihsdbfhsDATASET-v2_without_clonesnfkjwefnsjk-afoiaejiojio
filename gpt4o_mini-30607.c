//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5 // Size of the maze

// Maze representation
int maze[N][N] = {
    {1, 0, 1, 1, 1},
    {1, 1, 0, 0, 1},
    {0, 1, 1, 1, 1},
    {0, 0, 0, 0, 0},
    {1, 1, 1, 1, 1}
};

// Directions for movement: down, up, right, left
int dirX[] = { 1, -1, 0, 0 };
int dirY[] = { 0, 0, 1, -1 };

// Function to print the maze
void printMaze(int maze[N][N], int sol[N][N]) {
    printf("Maze:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (sol[i][j] == 1) {
                printf(" * "); // Path taken
            } else {
                printf(" %d ", maze[i][j]);
            }
        }
        printf("\n");
    }
}

// Recursive function to solve the maze
bool solveMazeUtil(int x, int y, int sol[N][N]) {
    // Check if (x, y) is a valid cell
    if (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1) {
        // Mark x, y as part of solution path
        sol[x][y] = 1;

        // Check if we have reached the bottom-right corner of the maze
        if (x == N - 1 && y == N - 1) {
            return true;
        }

        // Move in all four possible directions
        for (int i = 0; i < 4; i++) {
            if (solveMazeUtil(x + dirX[i], y + dirY[i], sol)) {
                return true;
            }
        }

        // If none of the moves work out, backtrack: unmark x, y as part of solution path
        sol[x][y] = 0;
    }

    return false; // Return false if no path is found from x, y
}

// Function to solve the maze
bool solveMaze() {
    int sol[N][N] = {0}; // Initialize solution matrix to 0

    if (solveMazeUtil(0, 0, sol) == false) {
        printf("No solution exists\n");
        return false;
    }

    printMaze(maze, sol); // Print the maze with the solution path
    return true;
}

// Main function
int main() {
    printf("Solving the Maze\n");
    if (solveMaze()) {
        printf("Solution found!\n");
    } else {
        printf("Solution not found.\n");
    }

    return 0;
}