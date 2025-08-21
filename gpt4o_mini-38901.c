//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define N 5

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%d ", maze[i][j]);
        printf("\n");
    }
}

// Function to check if a cell is valid
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function to solve the maze
void solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    // If (x,y) is the goal, mark it and print the solution
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        printf("Solution:\n");
        printMaze(solution);
        printf("\n");
        return;
    }

    // Check if current cell is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of the solution path
        solution[x][y] = 1;

        // Move forward in x direction
        solveMazeUtil(maze, x + 1, y, solution);

        // Move down in y direction
        solveMazeUtil(maze, x, y + 1, solution);

        // Backtrack: unmark x, y as part of the solution path
        solution[x][y] = 0;
    }
}

// Function to solve the maze
void solveMaze(int maze[N][N]) {
    int solution[N][N] = { { 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0 } };

    // Call the function to solve the maze
    solveMazeUtil(maze, 0, 0, solution);
}

int main() {
    // Example maze
    int maze[N][N] = { { 1, 0, 0, 0, 1 },
                       { 1, 1, 0, 1, 1 },
                       { 0, 1, 0, 0, 1 },
                       { 1, 1, 1, 1, 1 },
                       { 0, 0, 0, 0, 1 } };

    printf("Maze:\n");
    printMaze(maze);

    solveMaze(maze);

    return 0;
}