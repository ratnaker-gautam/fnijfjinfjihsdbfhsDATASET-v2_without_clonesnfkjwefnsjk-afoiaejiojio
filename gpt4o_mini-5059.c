//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define N 5

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf(" * ");
            else if (maze[i][j] == 0)
                printf(" . ");
            else
                printf(" X ");
        }
        printf("\n");
    }
}

// Function to check if a position is valid in the maze
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Function to solve the maze using backtracking
int solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    // If (x, y) is the bottom-right cell, we have found the solution
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return 1;
    }

    // Check if the current cell is valid
    if (isSafe(maze, x, y)) {
        // Mark the cell as part of the solution path
        solution[x][y] = 1;

        // Move forward in the x direction
        if (solveMazeUtil(maze, x + 1, y, solution))
            return 1;

        // If moving in x direction doesn't give a solution,
        // then move down in the y direction
        if (solveMazeUtil(maze, x, y + 1, solution))
            return 1;

        // If neither direction works, backtrack and unmark the cell
        solution[x][y] = 0;
        return 0;
    }
    return 0;
}

// Function to solve the maze
int solveMaze(int maze[N][N]) {
    int solution[N][N] = {0};

    if (solveMazeUtil(maze, 0, 0, solution) == 0) {
        printf("No solution exists\n");
        return 0;
    }

    printMaze(solution);
    return 1;
}

int main() {
    // Define a sample maze (1s are paths, 0s are walls)
    int maze[N][N] = {
        {1, 0, 0, 0, 1},
        {1, 1, 0, 1, 1},
        {0, 1, 1, 0, 0},
        {0, 0, 1, 1, 1},
        {1, 0, 0, 0, 1}
    };

    printf("The given maze is:\n");
    printMaze(maze);

    printf("The solution path is:\n");
    solveMaze(maze);

    return 0;
}