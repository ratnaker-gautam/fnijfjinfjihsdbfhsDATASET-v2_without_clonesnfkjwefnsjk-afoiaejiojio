//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define N 10 // Size of the maze
#define PATH 0
#define WALL 1
#define VISITED 2

void printMaze(int maze[N][N], int solved[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (solved[i][j] == 1) {
                printf(". "); // Path taken
            } else if (maze[i][j] == WALL) {
                printf("# "); // Wall
            } else {
                printf("  "); // Empty space
            }
        }
        printf("\n");
    }
    printf("\n");
}

int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && (maze[x][y] == PATH || maze[x][y] == VISITED));
}

int solveMaze(int maze[N][N], int x, int y, int solved[N][N]) {
    // If we reached the bottom right corner, mark it and return true
    if (x == N - 1 && y == N - 1) {
        solved[x][y] = 1;
        return 1;
    }

    // Check if the current position is valid
    if (isSafe(maze, x, y)) {
        // Mark this cell as part of the solution path
        solved[x][y] = 1;
        
        // Move forward in the x direction
        if (solveMaze(maze, x + 1, y, solved)) {
            return 1;
        }
        
        // If moving in x direction didn't work, then move down in y direction
        if (solveMaze(maze, x, y + 1, solved)) {
            return 1;
        }
        
        // If moving in either direction doesn't lead to a solution, backtrack
        solved[x][y] = 0;
    }
    return 0;
}

int main() {
    int maze[N][N] = {
        {0, 1, 0, 0, 0, 1, 0, 1, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 1, 1, 1},
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 0, 1},
        {0, 0, 0, 0, 1, 0, 1, 0, 0, 1},
        {1, 1, 1, 0, 1, 0, 1, 0, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 1, 0}
    };
    
    int solved[N][N] = {0}; // To keep track of the solution path
    
    printf("Original Maze:\n");
    printMaze(maze, solved); // Print the original maze

    if (solveMaze(maze, 0, 0, solved)) {
        printf("Maze solved:\n");
        printMaze(maze, solved); // Print the maze with the solution path
    } else {
        printf("No solution found!\n");
    }

    return 0;
}