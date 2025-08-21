//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf(" * ");
            } else if (maze[i][j] == 0) {
                printf("   ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Recursive function to solve the maze using Backtracking
bool solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    // Base conditions
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return true;
    }

    // Check if current position is valid
    if (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1) {
        // Mark x, y as part of solution path
        solution[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, solution))
            return true;

        // If moving in x direction doesn't lead to a solution, move down in y direction
        if (solveMazeUtil(maze, x, y + 1, solution))
            return true;

        // If none of the above movements work, backtrack
        solution[x][y] = 0;
        return false;
    }
    return false;
}

bool solveMaze(int maze[N][N]) {
    int solution[N][N] = { { 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0 } };

    if (solveMazeUtil(maze, 0, 0, solution)) {
        printMaze(solution);
        return true;
    }

    printf("No solution found.\n");
    return false;
}

int main() {
    // A sample maze, where 1's are paths and 0's are walls
    int maze[N][N] = { { 1, 0, 0, 0, 0 },
                       { 1, 1, 0, 1, 1 },
                       { 0, 1, 0, 0, 0 },
                       { 0, 1, 1, 1, 0 },
                       { 0, 0, 0, 1, 1 } };

    printf("Initial Maze:\n");
    printMaze(maze);

    if (!solveMaze(maze)) {
        printf("No path exists!\n");
    }

    return 0;
}